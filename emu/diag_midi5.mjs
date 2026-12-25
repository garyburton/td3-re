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
for(let i=0;i<20;i++)b.runCycles(UNIT);
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
const st=()=>`led=${b.ledWord.toString(16)} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)}`;
const key=(k,h=250,g=80)=>{b.setKey(k,1);run(h);b.setKey(k,0);run(g);};
b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x01,0xf7]);run(30);
b.midiTx.length=0; key(1); b.midiTx.length=0;
b.midiRx([0xfa]); run(20); console.log('FA',st(),'tx',hex(b.midiTx));
for(let i=1;i<=18;i++){
 b.midiTx.length=0;
 b.midiRx([0xf8]); run(20);
 console.log('F8#'+i,st(),'tx',hex(b.midiTx));
}
