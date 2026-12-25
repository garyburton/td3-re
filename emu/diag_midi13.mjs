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
 b.adcChannels[0]=1527;b.adcChannels[1]=0x400;b.adcChannels[2]=0x600;
 for(let i=0;i<150;i++)b.runCycles(UNIT);
 return b;
}
const msgs=[[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x01,0xf7],
[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1a,0x03,0xf7],
[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x0e,0x00,0x0b,0x10,0xf7],
[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x75,0xf7]];
// sequential
{
 const b=fresh(); let u=0;
 for(const msg of msgs){
  b.midiTx.length=0; b.midiRx(msg);
  torun: for(let i=0;i<200;i++){ b.runCycles(UNIT); u++; if(b.midiTx.length){ console.log('seq msg',msg[7].toString(16),'u',u,'tx',b.midiTx.map(x=>x.toString(16)).join(' ')); break torun; } }
 }
}
// individual fresh each
for(const msg of msgs){
 const b=fresh(); b.midiTx.length=0; b.midiRx(msg);
 for(let i=0;i<50;i++) b.runCycles(UNIT);
 console.log('fresh msg',msg[7].toString(16),'txlen',b.midiTx.length,'tx',b.midiTx.map(x=>x.toString(16)).join(' '),'ee',Buffer.from(b.eeprom.slice(0x3080,0x308c)).toString('hex'));
}
