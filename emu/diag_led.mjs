import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000; const u8=(b,a)=>b.e.mem_read(a,1)[0];
function mk(){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.adcChannels[0]=1527;b.adcChannels[1]=0x400;b.adcChannels[2]=0x200;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const led=(b)=>'0x'+(b.ledWord>>>0).toString(16);
const b=mk();
console.log('start', led(b));
tap(b,6); console.log('select slot1', led(b));
b.setKey(3,1); pump(b,60); console.log('F down', led(b));
tap(b,14,60,60); console.log('F+14 tap done', led(b));
b.setKey(3,0); pump(b,60); console.log('F up', led(b));
b.setKey(3,1); pump(b,60); tap(b,12,60,60); console.log('F+12', led(b)); b.setKey(3,0); pump(b,60);
b.setKey(3,1); pump(b,60); tap(b,19,60,60); console.log('F+19', led(b)); b.setKey(3,0); pump(b,60);
// pitch key held LEDs
const c=mk(); tap(c,2); console.log('pitch', led(c));
c.setKey(4,1); pump(c,60); console.log('C held', led(c)); c.setKey(4,0); pump(c,60); console.log('C up', led(c));
c.setKey(5,1); pump(c,60); console.log('C# held', led(c)); c.setKey(5,0); pump(c,60);
