import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT = 84000;
const u32 = (b, a) => b.u32(a) >>> 0;
function mk(){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.adcChannels[0]=1527;b.adcChannels[1]=0x400;b.adcChannels[2]=0x200;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const hold=(b,id,n=250)=>{b.setKey(id,1);pump(b,n);b.setKey(id,0);pump(b,60);};
const b=mk(); tap(b,2); tap(b,4); tap(b,6); tap(b,8); console.log('after CDE cur', u32(b,0x20000474));
hold(b,22,250); console.log('back1 cur', u32(b,0x20000474));
hold(b,22,250); console.log('back2 cur', u32(b,0x20000474));
hold(b,22,250); console.log('back3 cur', u32(b,0x20000474));
tap(b,22,60,60); console.log('back tap cur', u32(b,0x20000474));
