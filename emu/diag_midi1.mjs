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
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600; // pattern play stopped
function run(n){for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);}
run(150);
b.midiTx.length=0;
// SysEx identity request guess
const req=[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x70,0xf7];
b.midiRx(req);
run(40);
console.log('after identity midiTx',b.midiTx.map(x=>x.toString(16).padStart(2,'0')).join(' '));
console.log('parser state',Buffer.from(b.e.mem_read(0x2000048c,0x40)).toString('hex'));
// note on/off on channel 1
b.midiTx.length=0;
b.midiRx([0x90,0x3c,0x64]);
run(30);
console.log('after noteon midiTx',b.midiTx.map(x=>x.toString(16)).join(' '));
b.midiRx([0x80,0x3c,0x40]);
run(30);
console.log('after noteoff midiTx',b.midiTx.map(x=>x.toString(16)).join(' '));
console.log('gpio', b.gpio.map(g=>(g.octl>>>0).toString(16)));
