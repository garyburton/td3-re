import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
function fresh(){
 const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
 b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600;
 const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
 for(let i=0;i<20;i++)b.runCycles(UNIT);
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x01,0xf7]);run(30);
 return {b,run};
}
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
const key=(b,run,k,h=250,g=80)=>{b.setKey(k,1);run(h);b.setKey(k,0);run(g);};
function logClocks(label,b,run,n=10){
 let s=[]; for(let i=1;i<=n;i++){ b.midiTx.length=0; b.midiRx([0xf8]); run(20);
   if(i<=5 || (b.gpio[1].octl & 0x20)) s.push(`F8#${i} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} tx=${hex(b.midiTx)}`);
 }
 console.log(label, s.join(' | '));
}
// A: START key then clocks no FA
{
 const {b,run}=fresh(); key(b,run,1); console.log('A led',b.ledWord.toString(16)); logClocks('A START+F8s(noFA)',b,run,8);
}
// B: START key then FA then clocks
{
 const {b,run}=fresh(); key(b,run,1); b.midiRx([0xfa]); run(20); logClocks('B START+FA+F8s',b,run,8);
}
// C: FA then clocks then FC; check tx/gate and LED
{
 const {b,run}=fresh(); b.midiRx([0xfa]); run(20);
 b.midiTx.length=0; b.midiRx([0xf8]); run(20); console.log('C F8#1',hex(b.midiTx),'led',b.ledWord.toString(16));
 b.midiTx.length=0; b.midiRx([0xfc]); run(20); console.log('C FC tx',hex(b.midiTx),'gate',((b.gpio[1].octl>>>5)&1),'led',b.ledWord.toString(16));
}
// D: START key after FA before clocks
{
 const {b,run}=fresh(); b.midiRx([0xfa]); run(20); key(b,run,1); logClocks('D FA+START+F8s',b,run,8);
}
// E: source INT; FA/F8/FC with sequence running? check ignored transport, echo
{
 const {b,run}=fresh();
 // set source back INT via SysEx 1B 00
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x00,0xf7]);run(30);
 b.midiTx.length=0; key(b,run,1); run(100); b.midiTx.length=0;
 b.midiRx([0xfa]);run(20); b.midiRx([0xf8]);run(20); b.midiRx([0xfc]);run(20);
 console.log('E INT src running after FA/F8/FC tx',hex(b.midiTx).slice(0,120),'led',b.ledWord.toString(16),'gate',((b.gpio[1].octl>>>5)&1));
}
