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
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
const w32=(a,v)=>{b.e.mem_write(a,new Uint8Array([v&255,(v>>>8)&255,(v>>>16)&255,(v>>>24)&255]));};
// "configured" state so USB replies are attempted
b.e.mem_write(0x200000f1,new Uint8Array([3]));
const usbWrites=[]; const origW=b.usbWrite.bind(b);
b.usbWrite=(wa,v)=>{ usbWrites.push([wa>>>0,v>>>0]); return origW(wa,v); };
function injectPackets(pkts){
 const tail=u32(0x20000328);
 for(let i=0;i<pkts.length;i++) b.e.mem_write((0x20000724+((tail+i)&0x3ff))>>>0,new Uint8Array([pkts[i]&0xff]));
 w32(0x20000328,(tail+pkts.length)&0x3ff);
}
const raw=[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x75,0xf7];
const pkts=[];
for(let i=0;i<raw.length;i+=3){ const c=raw.slice(i,i+3); const last=i+3>=raw.length; const cin=last?4+c.length:4; pkts.push(cin,...c); while(c.length<3)c.push(0); }
console.log('pkts',pkts.map(x=>x.toString(16)).join(' '));
b.midiTx.length=0; usbWrites.length=0;
injectPackets(pkts);
for(let i=0;i<60;i++){ if(!b.runCycles(UNIT)){console.log('ERR',b.lastError);break;} }
console.log('usbWrites',usbWrites.map(([a,v])=>a.toString(16)+'='+v.toString(16)).join(' '));
console.log('buf 0x200006e4',Buffer.from(b.e.mem_read(0x200006e4,64)).toString('hex'));
console.log('midiTx',b.midiTx.map(x=>x.toString(16)).join(' '));
console.log('flags 0x20000504',b.e.mem_read(0x20000504,4).reduce((o,x,i)=>o|(x<<(8*i)),0).toString(16));
