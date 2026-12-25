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
b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x75,0xf7]);
const logs=[];
const origW=b.usbWrite.bind(b), origR=b.usbRead.bind(b);
b.usbWrite=(wa,v)=>{ logs.push(['W',wa>>>0,v>>>0]); return origW(wa,v); };
let n=0; for(let i=0;i<50;i++){ b.runCycles(UNIT); }
console.log('writes',logs.length);
for(const l of logs.slice(0,120)) console.log(l[0],l[1].toString(16),l[2].toString(16));
console.log('mem 0x50001000..',Buffer.from(b.e.mem_read(0x50001000,64)).toString('hex'));
