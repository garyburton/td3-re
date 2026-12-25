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
for(let i=0;i<150;i++)b.runCycles(UNIT);
function run(n){for(let i=0;i<n;i++)b.runCycles(UNIT);}
function combo(keys, hold=250, gap=60){for(const k of keys)b.setKey(k,1);run(hold);for(const k of keys)b.setKey(k,0);run(gap);}
function key(k,h=80,g=40){combo([k],h,g);}
combo([3,10]); key(4); key(6); combo([3,10]); // out ch 12, close
b.midiTx.length=0; combo([1],250,60); run(400);
console.log('note',b.midiTx.slice(0,16).map(x=>x.toString(16)));
b.midiTx.length=0; combo([1],250,60); run(100);
console.log('stop',b.midiTx.slice(-12).map(x=>x.toString(16)));
