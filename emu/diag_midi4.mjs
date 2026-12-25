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
const hex=a=>a.slice(0,80).map(x=>x.toString(16).padStart(2,'0')).join(' ');
const st=()=>`led=${b.ledWord.toString(16)} cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)}`;
const key=(k,h=250,g=80)=>{b.setKey(k,1);run(h);b.setKey(k,0);run(g);};
// set clock source MIDI via SysEx 1B 01
b.midiTx.length=0;
b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x01,0xf7]);run(30);
console.log('source set ee308b',b.eeprom[0x308b].toString(16),'tx',hex(b.midiTx));
b.midiTx.length=0;
key(1); console.log('after START',st(),'tx',hex(b.midiTx));
b.midiTx.length=0; run(40); console.log('idle 40u',st(),'tx',hex(b.midiTx));
b.midiTx.length=0; b.midiRx([0xfa]); run(20); console.log('after FA',st(),'tx',hex(b.midiTx));
b.midiTx.length=0; 
for(let i=0;i<3;i++){ b.midiRx([0xf8]); run(25); }
console.log('after 3 F8',st(),'tx',hex(b.midiTx));
b.midiTx.length=0; b.midiRx([0xfc]); run(20); console.log('after FC',st(),'tx',hex(b.midiTx));
// send F8 without FA
b.midiRx([0xf8]); run(25); console.log('after idle F8',st());
