import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
function fresh(adc=[1527,0xe00,0x600], warm=20){
  const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0]=adc[0];b.adcChannels[1]=adc[1];b.adcChannels[2]=adc[2];
  const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
  for(let i=0;i<warm;i++)b.runCycles(UNIT);
  return {b,run};
}
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
function key(b,run,k,h=250,g=80){b.setKey(k,1);run(h);b.setKey(k,0);run(g);}
// 1 read settings
{
 const {b,run}=fresh(); b.midiTx.length=0;
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x75,0xf7]); run(20);
 console.log('READ 0x75 ->',hex(b.midiTx));
}
// 2 MIDI note in pattern play
{
 const {b,run}=fresh(); b.midiTx.length=0;
 b.midiRx([0x90,0x3c,0x64]); run(30);
 console.log('pattern-play noteon tx',hex(b.midiTx),'gpio',b.gpio.map(g=>(g.octl>>>0).toString(16)));
 b.midiRx([0x80,0x3c,0x40]); run(20);
 console.log('pattern-play noteoff tx',hex(b.midiTx));
}
// 3 MIDI note in PITCH MODE (pattern write)
{
 const {b,run}=fresh([1527,0xe00,0x200]); key(b,run,2,250,80); // pitch mode
 console.log('pitch led',b.ledWord.toString(16));
 b.midiTx.length=0;
 b.midiRx([0x90,0x3c,0x64]); run(60);
 console.log('pitch noteon tx',hex(b.midiTx),'cv',(b.timers[0x40000000].chcv[0]>>>0).toString(16),'gpio',b.gpio.map(g=>(g.octl>>>0).toString(16)));
 b.midiRx([0x80,0x3c,0x40]); run(30);
 console.log('pitch noteoff tx',hex(b.midiTx),'gpio',b.gpio.map(g=>(g.octl>>>0).toString(16)));
}
// 4 external clock: set source MIDI via SysEx 1B 01, start, send FA + F8s
{
 const {b,run}=fresh(); key(b,run,1,250,80); // stop already maybe start? snapshot stopped; key start starts? maybe press stop? assume stopped
 b.midiTx.length=0;
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x01,0xf7]); run(30);
 console.log('after 1B01 tx',hex(b.midiTx),'ee308a/b',Buffer.from(b.eeprom.slice(0x308a,0x308c)).toString('hex'));
 key(b,run,1,250,80); // START
 b.midiTx.length=0;
 run(50); console.log('after start (MIDI clock) tx',hex(b.midiTx));
 b.midiRx([0xfa]); run(20); console.log('after FA tx',hex(b.midiTx));
 b.midiTx.length=0;
 for(let i=0;i<4;i++){ b.midiRx([0xf8]); run(50); }
 console.log('after 4xF8 tx',hex(b.midiTx));
}
