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
b.usbAttach(); b.usbTx.length=0; b.midiTx.length=0;
const core=()=>{const p=b.e.mem_read(0x20000574,4).reduce((o,x,i)=>o|(x<<(8*i)),0)>>>0;return [p,b.e.mem_read(p+0xd,1)[0]];};
console.log('core before',core());
const patBefore=Buffer.from(b.e.mem_read(0x20000d54,0x38)).toString('hex');
function packetizeSysex(raw){const out=[];for(let i=0;i<raw.length;i+=3){const c=raw.slice(i,i+3),last=i+3>=raw.length;out.push(last?4+c.length:4,...c);while(c.length<3)c.push(0);}return out;}
const logs=[]; const origW=b.usbWrite.bind(b); b.usbWrite=(wa,v)=>{logs.push([wa>>>0,v>>>0]); return origW(wa,v);};
b.usbMidiRx(packetizeSysex([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x77,0x00,0x00,0xf7]));
for(let i=0;i<150;i++){if(!b.runCycles(UNIT)){console.log('ERR',b.lastError);break;}}
console.log('core after',core(),'logs',logs.length,logs.slice(0,20).map(([a,v])=>a.toString(16)+'='+v.toString(16)).join(' '));
console.log('txlen',b.usbTx.length,'patchanged',patBefore!==Buffer.from(b.e.mem_read(0x20000d54,0x38)).toString('hex'));
console.log('ram 0x200005cc',Buffer.from(b.e.mem_read(0x200005cc,0x30)).toString('hex'));
