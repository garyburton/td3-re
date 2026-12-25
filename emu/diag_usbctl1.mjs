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
// controller state
const regs=new Map(snap.usb.map(([k,v])=>[k,v>>>0]));
const state={pendingA:0, pendingB:0, fifo:[], epint:{}, epOutBuf:[], usbIrq:0, log:[]};
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
const w32=(a,v)=>b.e.mem_write(a,new Uint8Array([v&255,(v>>>8)&255,(v>>>16)&255,(v>>>24)&255]));
regs.set(0x50000014,0); // device mode GINTSTS
regs.set(0x50000810,0xb); regs.set(0x50000814,0xb); // DIEPMSK/DOEPMSK
const origRead=b.usbRead.bind(b), origWrite=b.usbWrite.bind(b);
b.usbRead=(wa)=>{
 wa>>>=0;
 if(wa===0x50000818) return regs.get(wa)??0; // DAINTMSK (firmware writes ffffffff)
 if(wa===0x5000081c) return (state.pendingA | state.pendingB)>>>0;
 if(wa===0x50000014){ const v=regs.get(wa)??0; state.log.push('R GINTSTS '+v.toString(16)); return v; }
 if(wa>=0x50001000 && wa<0x50004000){ const off=wa-0x50001000; return fifoReadWord(off); }
 return regs.get(wa)??0;
};
function fifoReadWord(off){ const i=off>>2; const bts=[0,1,2,3].map(k=>state.fifo[i*4+k]||0); return (bts[0]|bts[1]<<8|bts[2]<<16|bts[3]<<24)>>>0; }
b.usbWrite=(wa,v)=>{
 wa>>>=0; v>>>=0;
 state.log.push('W '+wa.toString(16)+'='+v.toString(16));
 if(wa>=0x50001000 && wa<0x50004000){ const off=wa-0x50001000; for(let k=0;k<4;k++) state.fifo[off+k]=(v>>(8*k))&255; return; }
 if(wa>=0x50000908 && wa<0x50000b80 && ((wa-0x900)%0x20===8 || (wa-0xb00)%0x20===8)){ // endpoint IN/OUT INT write-clear
   const old=regs.get(wa)??0xff; regs.set(wa, old & ~v); return;
 }
 if(wa===0x5000081c){ // firmware maybe clears DAINT? ignore
   return;
 }
 if(wa===0x50000014){ // write 1 to clear GINTSTS bits
   const old=regs.get(wa)??0; regs.set(wa, old & ~v); return;
 }
 if(wa===0x50000010){ // GRSTCTL self-clearing bits
   regs.set(wa, v & ~0x20); return;
 }
 regs.set(wa, v);
};
b.usbWrite(0,0);
// helper pend endpoint interrupt
function pendOut(ep, bit){ const a=0x50000b08+ep*0x20; regs.set(a,(regs.get(a)??0)|bit); state.pendingB |= (1<<(16+ep)); }
function pendIn(ep, bit){ const a=0x50000908+ep*0x20; regs.set(a,(regs.get(a)??0)|bit); state.pendingA |= (1<<ep); }
function raiseUsb(){ const m=0x50000014; regs.set(m,(regs.get(m)??0)|0x80000); b.pend(67); }
function injectSetup(pkt){
 const core=u32(0x20000574);
 b.e.mem_write(core+0x24,new Uint8Array(pkt));
 pendOut(0,8); raiseUsb();
}
console.log('core before',Buffer.from(b.e.mem_read(u32(0x20000574),0x40)).toString('hex'));
state.fifo.length=0;
injectSetup([0x80,0x06,0x00,0x01,0x00,0x00,0x12,0x00]);
for(let i=0;i<20;i++){ if(!b.runCycles(UNIT)){console.log('ERR',b.lastError);break;} }
const core=u32(0x20000574);
console.log('core after',Buffer.from(b.e.mem_read(core,0x60)).toString('hex'));
console.log('regs 900/910/920/930/b00/b10', ['900','910','920','930','b00','b10'].map(x=>(regs.get(parseInt(x,16)+0x50000000)??0).toString(16)).join(' '));
console.log('fifo0',state.fifo.slice(0,64).map(x=>x.toString(16).padStart(2,'0')).join(' '));
console.log('log tail',state.log.slice(-50).join(' | '));
console.log('pendingA/B',state.pendingA.toString(16),state.pendingB.toString(16));
