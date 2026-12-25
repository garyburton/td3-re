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
b.e.hook_add(uc.HOOK_CODE, (h,a,sz)=>{ b.w32(0x2000002c,0); }, null, 0x800b0a8, 0x800b0a9);
b.e.hook_add(uc.HOOK_CODE, (h,a,sz)=>{ b.w32(0x2000002c,0); }, null, 0x800b010, 0x800b011);
const regs=new Map(snap.usb.map(([k,v])=>[k,(v>>>0)]));
regs.set(0x50000014,0); regs.set(0x50000810,0xb); regs.set(0x50000814,0xb);
for(let ep=0;ep<4;ep++) regs.set(0x50000918+ep*0x20,0x40);
const st={pendIn:0,pendOut:0,fifo:[],bytes:[],log:[]};
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
const core=()=>u32(0x20000574);
b.usbRead=(wa)=>{
 wa>>>=0;
 if(wa===0x50000818) return (regs.get(wa)??0)>>>0;
 if(wa===0x5000081c) return (st.pendIn | st.pendOut)>>>0;
 if(wa>=0x50001000 && wa<0x50004000){ const ep=(wa-0x50001000)>>12; const q=st.fifo[ep]||[]; const w=q.shift()||0; return w>>>0; }
 return (regs.get(wa)??0)>>>0;
};
b.usbWrite=(wa,v)=>{
 wa>>>=0; v>>>=0; st.log.push('W '+wa.toString(16)+'='+v.toString(16));
 if(wa>=0x50001000 && wa<0x50004000){ const ep=(wa-0x50001000)>>12; (st.fifo[ep]??=[]).push(v>>>0); return; }
 if(wa>=0x50000908 && wa<0x50000b80 && ((wa-0x900)%0x20===8 || (wa-0xb00)%0x20===8)){ const old=regs.get(wa)??0; regs.set(wa, old & ~v); return; }
 if(wa===0x50000014){ const old=regs.get(wa)??0; regs.set(wa, old & ~v); return; }
 if(wa===0x50000010){ regs.set(wa, v & ~0x20); return; }
 regs.set(wa,v);
 if(wa===0x50000834){
   for(let ep=0;ep<4;ep++) if(v&(1<<ep)){
     regs.set(0x50000908+ep*0x20,(regs.get(0x50000908+ep*0x20)??0)|0x80);
     st.pendIn |= 1<<ep; regs.set(0x50000014,(regs.get(0x50000014)??0)|0x40000); b.pend(67);
   }
 }
};
function raiseUsb(mask){ regs.set(0x50000014,(regs.get(0x50000014)??0)|mask); b.pend(67); }
function run(n){ for(let i=0;i<n;i++){ if(!b.runCycles(UNIT)){ if(!/ISR_TIMEOUT/.test(String(b.lastError))) console.log('ERR',b.lastError); break; } } }
function sendSetup(pkt){ b.e.mem_write(core()+0x24,new Uint8Array(pkt)); regs.set(0x50000b08,(regs.get(0x50000b08)??0)|8); st.pendOut|=1<<16; raiseUsb(0x80000); run(4); }
function ackIn(ep=0){ regs.set(0x50000908+ep*0x20,(regs.get(0x50000908+ep*0x20)??0)|1); st.pendIn|=1<<ep; raiseUsb(0x40000); run(3); }
function ackOut(ep=0){ regs.set(0x50000b08+ep*0x20,(regs.get(0x50000b08+ep*0x20)??0)|1); st.pendOut|=1<<(16+ep); raiseUsb(0x80000); run(3); }
function drainFifo(ep=0){ const q=st.fifo[ep]||[]; while(q.length){ const w=q.shift(); st.bytes.push(w&255,(w>>>8)&255,(w>>>16)&255,(w>>>24)&255); } }
function pendingBytes(ep=0){ const q=st.fifo[ep]||[]; const a=[]; while(q.length){ const w=q.shift(); a.push(w&255,(w>>>8)&255,(w>>>16)&255,(w>>>24)&255); } return a; }
function ctrlIn(setup,wlen){ st.fifo[0]=[]; sendSetup(setup); const out=[]; let pending=[]; let guard=0;
 while(guard++<30){
   run(2); pending.push(...pendingBytes(0));
   const state=b.e.mem_read(core(),0x20)[0xe];
   let xfer=(regs.get(0x50000910)>>>0)&0x7f;
   if(xfer>0 && pending.length>=xfer && state===2){
     out.push(...pending.splice(0,xfer)); ackIn(0); run(2); pending.push(...pendingBytes(0));
     if(out.length>=wlen) break;
   } else if(state===5) break;
   else if(state!==2 && pending.length) { /*status*/ }
 }
 const stt=b.e.mem_read(core(),0x20)[0xe];
 if(stt===5){ ackOut(0); }
 return Buffer.from(out);
}
function ctrlNoData(setup){ sendSetup(setup); const stt=b.e.mem_read(core(),0x20)[0xe];
 if(stt===4){ run(3); ackIn(0); }
 else if(stt===5){ ackOut(0); }
 return stt;
}
raiseUsb(0x800); run(5); raiseUsb(0x1000); run(10);
console.log('dev',ctrlIn([0x80,0x06,0x00,0x01,0x00,0x00,0x12,0x00],18).toString('hex'));
console.log('cfg9',ctrlIn([0x80,0x06,0x00,0x02,0x00,0x00,0x09,0x00],9).toString('hex'));
const cfg=ctrlIn([0x80,0x06,0x00,0x02,0x00,0x00,0x65,0x00],0x65);
console.log('cfg',cfg.length,cfg.toString('hex'));
for(const i of [0,1,2,3,4]){ const len=i===0?4:0x80; const r=ctrlIn([0x80,0x06,i,0x03,0x09,0x04,len,0x00],len); console.log('str'+i,r.length,r.toString('latin1')); }
console.log('SET_ADDRESS',ctrlNoData([0x00,0x05,0x05,0x00,0x00,0x00,0x00,0x00]),'DCFG',(regs.get(0x50000800)>>>0).toString(16),'state',b.e.mem_read(core(),0x20)[0xd]);
console.log('SET_CONFIG1',ctrlNoData([0x00,0x09,0x01,0x00,0x00,0x00,0x00,0x00]),'state',b.e.mem_read(core(),0x20)[7]??'',b.e.mem_read(core(),0x20)[0xd],'statee',b.e.mem_read(core(),0x20)[0xe]);
console.log('GET_CONFIG',ctrlIn([0x80,0x08,0x00,0x00,0x00,0x00,0x01,0x00],1).toString('hex'));
console.log('after state',b.e.mem_read(core(),0x20)[0xd], 'classcb',u32(core()+0x110).toString(16), 'lastErr',b.lastError);
console.log('endiag',[0,1,2].map(ep=>['i'+ep,(regs.get(0x50000900+ep*0x20)>>>0).toString(16),'o'+ep,(regs.get(0x50000b00+ep*0x20)>>>0).toString(16)]).flat().join(' '));
console.log('log tail',st.log.slice(-60).join(' | '));
