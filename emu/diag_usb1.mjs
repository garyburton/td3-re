import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600;
const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
for(let i=0;i<150;i++)b.runCycles(UNIT);
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
console.log('indices u32 @324',u32(0x20000324),u32(0x20000328),'bytes',Buffer.from(b.e.mem_read(0x20000320,0x20)).toString('hex'));
// inject USB-MIDI Note On packet: cable0 CIN9 -> 09 90 3c 64
let head=u32(0x20000324), tail=u32(0x20000328);
console.log('head/tail',head,tail,'free',((head-tail)&0x3ff));
const ring=0x20000724;
const pkt=[0x09,0x90,0x3c,0x64];
for(let i=0;i<4;i++){ b.e.mem_write((ring+((tail+i)&0x3ff))>>>0, new Uint8Array([pkt[i]])); }
// update tail (maybe at +4 if 32-bit? test write32)
b.e.mem_write(0x20000328, new Uint8Array([(tail+4)&0xff,((tail+4)>>8)&0xff,0,0]));
console.log('after tail write',u32(0x20000324),u32(0x20000328));
b.midiTx.length=0;
run(30);
console.log('after inject cv',(b.timers[0x40000000].chcv[0]>>>0).toString(16),'gate',((b.gpio[1].octl>>>5)&1),'accent',(((b.gpio[1].octl>>>3)&1)===0?1:0),'tx',b.midiTx.map(x=>x.toString(16)).join(' '));
console.log('indices after',u32(0x20000324),u32(0x20000328),'midi struct',Buffer.from(b.e.mem_read(0x200005cc,0x20)).toString('hex'));
