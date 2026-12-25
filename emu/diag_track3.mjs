import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
const u8=(b,a)=>b.e.mem_read(a,1)[0];
const u32=(b,a)=>b.u32(a)>>>0;
function pat(notes, steps, triplet=0, acc=0, slide=0, rest=0) {
  const p=new Uint8Array(0x38);
  p[0]=1; p[0x32]=steps; p[0x31]=triplet;
  for (let i=0;i<16;i++) p[1+i]=(i<notes.length?notes[i]:0x18);
  if (acc>0) p[0x11+acc-1]=1;
  if (slide>0) p[0x21+slide-1]=1;
  const mask = (1<<steps)-1; p[0x34]=mask&0xff; p[0x35]=(mask>>8)&0xff;
  p[0x36]=rest&0xff; p[0x37]=(rest>>8)&0xff;
  return p;
}
const ee=new Uint8Array(65536).fill(0xff);
const boot=fs.readFileSync('/workspace/td3-base/traces/boot_eeprom.bin'); ee.set(boot);
// patterns blocks 0..3: 4-step, distinct pitches; block0 has slide on step? keep simple
ee.set(pat([0x18,0x1a,0x1c,0x1e],4), 0*0x40);
ee.set(pat([0x20,0x22,0x24,0x26],4), 1*0x40);
ee.set(pat([0x28,0x2a,0x2c,0x2e],4), 2*0x40);
ee.set(pat([0x30,0x30,0x30,0x30],4,0,0,0,0), 3*0x40);
// track 0 (knob 0xe00): entries 0..3 = blocks 0..3, transposes 0,1,2,0
const base=0x1000;
ee[base+0]=0x00; ee[base+1]=0x11; ee[base+2]=0x22; ee[base+3]=0x03;
ee[base+0xfa]=4; // track length = 4 entries
function mk(modeAdc, ga){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.eeprom=ee.slice();b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const st=(b)=>`mode=${u8(b,0x200003d4)} trk=${u32(b,0x200003f4)} grpB=${u32(b,0x200003f8)} slot=${u32(b,0x20000be4+4)} sec=${u8(b,0x20000be4+0x10)} 404=${u32(b,0x20000404)} pos=${u32(b,0x20000418)} trsp=${u32(b,0x200003cc)} len=${u8(b,0x20000d8c+0xfa)} fb=${u8(b,0x20000d8c+0xfb)} 47c=${u32(b,0x2000047c)} 384=${u32(b,0x20000384)} 458=${u32(b,0x20000458)}`;
console.log('== TRACK PLAY start');
const b=mk(0x900,0xe00);
console.log(st(b));
b.setKey(1,1); for(let i=0;i<250;i++)b.runCycles(UNIT); b.setKey(1,0);
// record events 1500 units
let last='', u=0;
for (let i=0;i<1600;i++){ b.runCycles(UNIT); u++; const gate=(b.gpio[1].octl>>>5)&1, cv=(b.timers[0x40000000].chcv[0]>>>0).toString(16), pos=u32(b,0x20000418), slot=u32(b,0x20000be4+4), sec=u8(b,0x20000be4+0x10), trsp=u32(b,0x200003cc); const midi=b.midiTx.map(x=>x.toString(16)).join(' '); const key=`g${gate} p${pos} s${slot}${sec} t${trsp} m${midi}`; if(key!==last){console.log('u'+u,key,'cv=0x'+cv);last=key;} else if(midi) console.log('u'+u,'midi-only',midi); b.midiTx.length=0;}
console.log('end',st(b));
