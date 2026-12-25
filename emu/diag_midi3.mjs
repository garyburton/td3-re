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
const status=(b)=>`cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} a=${((b.gpio[1].octl>>>3)&1)===0?1:0} s=${((b.gpio[0].octl>>>3)&1)}`;
const sysex=(b,run,bytes)=>{b.midiTx.length=0;b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,...bytes,0xf7]);run(20);};
// A: pattern play note
{
 const {b,run}=fresh(0x600); b.midiTx.length=0;
 console.log('A init',status(b));
 b.midiRx([0x90,0x3c,0x64]); run(20); console.log('A noteon',status(b),'tx',hex(b.midiTx));
 b.midiRx([0x90,0x3c,0x00]); run(20); console.log('A vel0',status(b),'tx',hex(b.midiTx));
}
// B: pitch mode via key2 and note
{
 const {b,run}=fresh(0x200);
 b.setKey(2,1);run(80);b.setKey(2,0);run(40);
 console.log('B after key2',status(b),'led',b.ledWord.toString(16));
 b.midiRx([0x90,0x3c,0x64]);run(20);console.log('B noteon',status(b));
 b.midiRx([0x80,0x3c,0]);run(20);console.log('B noteoff',status(b));
}
// C: channel filter: set in-channel 2 (out 0) via SysEx 0E 00 00 01; check eeprom then notes ch1 vs ch2
{
 const {b,run}=fresh(0x200);
 b.midiTx.length=0;
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x0e,0x00,0x00,0x01,0xf7]);run(30);
 console.log('C after 0E tx',hex(b.midiTx),'ee3081/2',Buffer.from(b.eeprom.slice(0x3081,0x3083)).toString('hex'));
 b.midiTx.length=0;
 b.midiRx([0x90,0x3c,0x64]);run(20);console.log('C ch1',status(b),'tx',hex(b.midiTx));
 b.midiRx([0x80,0x3c,0]);run(20);
 b.midiTx.length=0;
 b.midiRx([0x91,0x3e,0x64]);run(20);console.log('C ch2',status(b),'tx',hex(b.midiTx));
}
// D: omni in-channel 16 (0x10), notes ch1 and ch10
{
 const {b,run}=fresh(0x200);
 b.midiTx.length=0;
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x0e,0x00,0x00,0x10,0xf7]);run(30);
 console.log('D ee3081',Buffer.from(b.eeprom.slice(0x3081,0x3083)).toString('hex'));
 b.midiRx([0x90,0x3c,0x64]);run(20);console.log('D ch1',status(b));
 b.midiRx([0x80,0x3c,0]);run(20);
 b.midiRx([0x9a,0x40,0x64]);run(20);console.log('D ch11',status(b));
}
