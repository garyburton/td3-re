import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
function fresh(mode=0x200){
 const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
 b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=mode;
 const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
 for(let i=0;i<20;i++)b.runCycles(UNIT);
 return {b,run};
}
const st=b=>`cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} a=${((b.gpio[1].octl>>>3)&1)===0?1:0} B=${(b.gpio[1].octl>>>0).toString(16)}`;
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
for(const v of [1,2,10,20,32,40,48,50,60,63,64,65,80,100,127]){
 const {b,run}=fresh(0x200); b.midiTx.length=0;
 b.midiRx([0x90,0x3c,v]); run(30);
 console.log('vel',v,st(b),'tx',hex(b.midiTx));
}
// panel key in pitch mode compare
{
 const {b,run}=fresh(0x200);
 b.setKey(2,1);run(100);b.setKey(2,0);run(60);
 // press a key id e.g. 4 (C) hold
 b.setKey(4,1);run(30); console.log('panel key down',st(b));
 b.setKey(4,0);run(30); console.log('panel key up',st(b));
}
// MIDI note off/on overlap/alternate notes and channel
{
 const {b,run}=fresh(0x200);
 b.midiRx([0x90,0x3c,0x64]);run(20); console.log('n1',st(b));
 b.midiRx([0x90,0x40,0x64]);run(20); console.log('n2 no off',st(b));
 b.midiRx([0x80,0x3c,0]);run(20); console.log('off old',st(b));
 b.midiRx([0x80,0x40,0]);run(20); console.log('off new',st(b));
}
