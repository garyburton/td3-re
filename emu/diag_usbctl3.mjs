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
const regs=new Map(snap.usb.map(([k,v])=>[k,(v>>>0)]));
regs.set(0x50000014,0); regs.set(0x50000810,0xb); regs.set(0x50000814,0xb);
for(let ep=0;ep<4;ep++) regs.set(0x50000918+ep*0x20,0x10);
const st={pendIn:0,pendOut:0,fifo:new Uint8Array(0x400),log:[]};
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
const w32=(a,v)=>b.e.mem_write(a,new Uint8Array([v&255,(v>>>8)&255,(v>>>16)&255,(v>>>24)&255]));
b.usbRead=(wa)=>{
 wa>>>=0;
 if(wa===0x50000818) return (regs.get(wa)??0)>>>0;
 if(wa===0x5000081c) return (st.pendIn | st.pendOut)>>>0;
 if(wa>=0x50001000 && wa<0x50004000){ const off=wa-0x50001000; return (st.fifo[off]|st.fifo[off+1]<<8|st.fifo[off+2]<<16|st.fifo[off+3]<<24)>>>0; }
 return (regs.get(wa)??0)>>>0;
};
let autoTx=true;
b.usbWrite=(wa,v)=>{
 wa>>>=0; v>>>=0; st.log.push('W '+wa.toString(16)+'='+v.toString(16));
 if(wa>=0x50001000 && wa<0x50004000){ const off=wa-0x50001000; for(let k=0;k<4;k++) st.fifo[off+k]=(v>>(8*k))&255; return; }
 if(wa>=0x50000908 && wa<0x50000b80 && ((wa-0x900)%0x20===8 || (wa-0xb00)%0x20===8)){ const old=regs.get(wa)??0; regs.set(wa, old & ~v); return; }
 if(wa===0x50000014){ const old=regs.get(wa)??0; regs.set(wa, old & ~v); return; }
 if(wa===0x50000010){ regs.set(wa, v & ~0x20); return; }
 regs.set(wa,v);
 if(autoTx && wa===0x50000834 && (v&1)) {
   console.log('TXFEMP trigger');
   regs.set(0x50000908, (regs.get(0x50000908)??0)|0x80);
   st.pendIn |= 1; regs.set(0x50000014,(regs.get(0x50000014)??0)|0x40000); b.pend(67);
 }
};
function raiseUsb(mask){ regs.set(0x50000014,(regs.get(0x50000014)??0)|mask); b.pend(67); }
function run(n){ for(let i=0;i<n;i++){ if(!b.runCycles(UNIT)){console.log('ERR',b.lastError); break;} } }
const core=()=>u32(0x20000574);
const coreDump=(label)=>{ const c=core(); const m=b.e.mem_read(c,0x60); console.log(label,'state',m[0xd],m[0xe],'len',u32(c+0x18),u32(c+0x1c),'ep0 type/mps',m[0x3c],u32(c+0x40),'setup',Buffer.from(b.e.mem_read(c+0x24,8)).toString('hex')); };
// reset + enumdone
console.log('init state',coreDump('init'));
raiseUsb(0x800); run(10); coreDump('after USBRST');
raiseUsb(0x1000); run(10); coreDump('after ENUMDONE');
console.log('DIEPMSK/DOEPMSK',(regs.get(0x50000810)>>>0).toString(16),(regs.get(0x50000814)>>>0).toString(16),'DAINTMSK',(regs.get(0x50000818)>>>0).toString(16));
// setup GET_DESCRIPTOR device
b.e.mem_write(core()+0x24,new Uint8Array([0x80,0x06,0x00,0x01,0x00,0x00,0x12,0x00]));
regs.set(0x50000b08,(regs.get(0x50000b08)??0)|8); st.pendOut|=1<<16; raiseUsb(0x80000); run(10);
coreDump('after setup');
console.log('DIEPCTL0',(regs.get(0x50000900)>>>0).toString(16),'TSIZ0',(regs.get(0x50000910)>>>0).toString(16),'EMPMSK',(regs.get(0x50000834)>>>0).toString(16));
console.log('fifo',Array.from(st.fifo.slice(0,32)).map(x=>x.toString(16).padStart(2,'0')).join(' '));
console.log('log tail',st.log.slice(-30).join(' | '));
