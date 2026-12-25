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
const strat=(b,a,n)=>Buffer.from(b.e.mem_read(a,n)).toString('hex');
function pat(notes, steps, mask=null, rest=0){const p=new Uint8Array(0x38);p[0]=1;p[0x32]=steps;for(let i=0;i<16;i++)p[1+i]=(i<notes.length?notes[i]:0x18);const m=mask??((1<<steps)-1);p[0x34]=m&0xff;p[0x35]=(m>>8)&0xff;p[0x36]=rest&0xff;p[0x37]=(rest>>8)&0xff;return p;}
const boot=fs.readFileSync('/workspace/td3-base/traces/boot_eeprom.bin');
function mk(modeAdc,ga=0xe00){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));const ee=new Uint8Array(65536).fill(0xff);ee.set(boot);ee.set(pat([0x18,0x1a,0x1c,0x1e],4),0*0x40);ee.set(pat([0x20,0x22,0x24,0x26],4),1*0x40);ee.set(pat([0x28,0x2a,0x2c,0x2e],4),2*0x40);ee.set(pat([0x30,0x30,0x30,0x30],4),3*0x40);ee.set([0x01,0x02,0x03,0x01],0x1000);ee[0x1000+0xfa]=4;b.eeprom=ee;b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const b=mk(0xc00);
b.midiTx.length=0;
b.setKey(1,1); pump(b,250); b.setKey(1,0); pump(b,20); b.midiTx.length=0; console.log('404 before start',u32(b,0x20000404).toString(16));
const logEv=(label)=>{console.log(label,'404=',u32(b,0x20000404).toString(16),'pos',u32(b,0x20000418),'384',u32(b,0x20000384),'midi',b.midiTx.map(x=>x.toString(16)).join(' '));b.midiTx.length=0;};
console.log('start'); logEv('t0');
// run 4 steps of block0 (pattern length 4 steps ~ 1188u)
for(let i=0;i<300;i++){b.runCycles(UNIT); if(b.midiTx.length) {console.log('u'+(i+21),b.midiTx.map(x=>x.toString(16)).join(' '),'404='+u32(b,0x20000404).toString(16),'pos='+u32(b,0x20000418));b.midiTx.length=0;}}
console.log('after 1 pattern');
tap(b,8,60,60);
console.log('after tap E selection: 384',u32(b,0x20000384),'c',u32(b,0x20000c00),u32(b,0x20000c04),u32(b,0x20000c08),'404=',u32(b,0x20000404).toString(16));
for(let i=0;i<1400;i++){b.runCycles(UNIT); if(b.midiTx.length){console.log('afterSel u'+i,b.midiTx.map(x=>x.toString(16)).join(' '),'404='+u32(b,0x20000404).toString(16),'pos='+u32(b,0x20000418),'384='+u32(b,0x20000384));b.midiTx.length=0;}}
console.log('before WN hold');
b.setKey(23,1); pump(b,220); b.setKey(23,0); pump(b,40);
console.log('after WN: pos',u32(b,0x20000418),'384',u32(b,0x20000384),'track',strat(b,0x20000d8c,8),'ee',Buffer.from(b.eeprom.slice(0x1000,0x1006)).toString('hex'));
