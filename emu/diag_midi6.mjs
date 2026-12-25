import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
function fresh(mode=0x600){
 const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
 b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=mode;
 const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
 for(let i=0;i<20;i++)b.runCycles(UNIT);
 return {b,run};
}
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
const st=b=>`led=${b.ledWord.toString(16)} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} a=${((b.gpio[1].octl>>>3)&1)===0?1:0} B=${(b.gpio[1].octl>>>0).toString(16)}`;
const key=(b,run,k,h=250,g=80)=>{b.setKey(k,1);run(h);b.setKey(k,0);run(g);};
const setSrc=(b,run,s)=>{b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,s,0xf7]);run(25);};
// 1 FA+clocks without START key
{
 const {b,run}=fresh(); setSrc(b,run,1); b.midiTx.length=0;
 b.midiRx([0xfa]); run(20); let s=[]; s.push('FA '+st(b));
 for(let i=1;i<=10;i++){ b.midiTx.length=0; b.midiRx([0xf8]); run(20); s.push(`F8#${i} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} tx=${hex(b.midiTx)}`); }
 console.log('1 noSTART-Key:\n '+s.join('\n '));
}
// 2 F8 without FA
{
 const {b,run}=fresh(); setSrc(b,run,1); b.midiTx.length=0;
 let s=[]; for(let i=1;i<=8;i++){ b.midiTx.length=0; b.midiRx([0xf8]); run(20); s.push(`F8#${i} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} tx=${hex(b.midiTx)}`); }
 console.log('2 F8-no-FA:\n '+s.join('\n '));
}
// 3 START key + FA + 12 F8, then FC, FB, 6 F8
{
 const {b,run}=fresh(); setSrc(b,run,1); key(b,run,1); b.midiTx.length=0;
 b.midiRx([0xfa]); run(20);
 let s=[]; for(let i=1;i<=12;i++){ b.midiRx([0xf8]); run(20); if(i===4||i===10) s.push(`F8#${i} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)}`); }
 s.push('beforeFC led='+b.ledWord.toString(16));
 b.midiRx([0xfc]); run(20); s.push('afterFC '+st(b));
 b.midiRx([0xfb]); run(20); s.push('afterFB '+st(b));
 for(let i=1;i<=8;i++){ b.midiRx([0xf8]); run(20); if(i===1||i===4||i===7) s.push(`contF8#${i} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)}`); }
 console.log('3 continue:\n '+s.join('\n '));
}
// 4 note velocity/accent/omni
{
 const {b,run}=fresh(0x200);
 b.midiTx.length=0; b.midiRx([0x90,0x3c,0x64]); run(20); console.log('4 vel100',st(b));
 b.midiRx([0x80,0x3c,0]); run(20);
 b.midiRx([0x90,0x3c,0x01]); run(20); console.log('4 vel1',st(b));
 b.midiRx([0x80,0x3c,0]); run(20);
 b.midiRx([0x90,0x3c,0x7f]); run(20); console.log('4 vel127',st(b));
 b.midiRx([0x80,0x3c,0]); run(20);
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x0e,0x00,0x00,0x10,0xf7]);run(30);
 console.log('omni ee',b.eeprom[0x3081].toString(16));
 for(const ch of [0,1,9,15]){
   b.midiRx([0x90|ch,0x3c,0x64]); run(30); console.log('omni ch'+(ch+1),st(b));
   b.midiRx([0x80|ch,0x3c,0]); run(20);
 }
}
