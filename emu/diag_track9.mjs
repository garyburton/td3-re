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
const hx=(b,a,n)=>Buffer.from(b.e.mem_read(a,n)).toString('hex');
function pat(notes, steps){const p=new Uint8Array(0x38);p[0]=1;p[0x32]=steps;for(let i=0;i<16;i++)p[1+i]=(i<notes.length?notes[i]:0x18);const m=(1<<steps)-1;p[0x34]=m&0xff;p[0x35]=(m>>8)&0xff;return p;}
const boot=fs.readFileSync('/workspace/td3-base/traces/boot_eeprom.bin');
function mk(modeAdc,ga=0xe00){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));const ee=new Uint8Array(65536).fill(0xff);ee.set(boot);ee.set(pat([0x18,0x1a,0x1c,0x1e],4),0);ee.set(pat([0x20,0x22,0x24,0x26],4),1);ee.set(pat([0x28,0x2a,0x2c,0x2e],4),2);ee.set(pat([0x30,0x30,0x30,0x30],4),3);ee.set([0x01,0x02,0x03,0x01],0x1000);ee[0x1000+0xfa]=4;b.eeprom=ee;b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
for (const [name,modeAdc] of [['TRACK WRITE',0xc00],['TRACK PLAY',0x900]]){
  const b=mk(modeAdc);
  const st=()=>`act=${u32(b,0x20000428)} step=${u32(b,0x20000418+8)} noteIdx=${u32(b,0x20000418+0x14)} half=${u32(b,0x20000418+0xc)} 404=${u32(b,0x20000404).toString(16)} pat=${hx(b,0x20000d54,0x38)} trans=${u32(b,0x20000418+0x2c)} stepidx=${u32(b,0x20000418+8)}`;
  console.log('==',name,'before start\n ',st());
  b.setKey(1,1); for(let i=0;i<250;i++)b.runCycles(UNIT); b.setKey(1,0);
  console.log('after start hold\n ',st());
  b.midiTx.length=0;
  let notes=[];
  for(let i=0;i<700;i++){b.runCycles(UNIT); if(b.midiTx.length){notes.push(`u${i}:${b.midiTx.map(x=>x.toString(16)).join(' ')}`);b.midiTx.length=0;}}
  console.log('events:',notes.slice(0,15).join(' | '));
  console.log('after run\n ',st());
}
