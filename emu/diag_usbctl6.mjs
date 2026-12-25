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
for(let ep=0;ep<4;ep++) regs.set(0x50000918+ep*0x20,0x10);
const st={pendIn:0,pendOut:0,fifo:[],log:[]};
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
const core=()=>u32(0x20000574);
b.usbRead=(wa)=>{
 wa>>>=0;
 if(wa===0x50000818) return (regs.get(wa)??0)>>>0;
 if(wa===0x5000081c) return (st.pendIn | st.pendOut)>>>0;
 if(wa>=0x50001000 && wa<0x50004000){ const ep=((wa-0x50001000)>>12); const q=st.fifo[ep]||[]; const w=q.shift()||0; return w>>>0; }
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
function sendSetup(pkt){ b.e.mem_write(core()+0x24,new Uint8Array(pkt)); regs.set(0x50000b08,(regs.get(0x50000b08)??0)|8); st.pendOut|=1<<16; raiseUsb(0x80000); run(5); }
function ackIn(ep=0){ regs.set(0x50000908+ep*0x20,(regs.get(0x50000908+ep*0x20)??0)|1); st.pendIn|=1<<ep; raiseUsb(0x40000); run(4); }
function ackOut(ep=0){ regs.set(0x50000b08+ep*0x20,(regs.get(0x50000b08+ep*0x20)??0)|1); st.pendOut|=1<<(16+ep); raiseUsb(0x80000); run(4); }
function takeFifo(ep,n){ const q=st.fifo[ep]||[]; const out=[]; while(out.length<n && q.length){ const w=q.shift(); out.push(w&255,(w>>>8)&255,(w>>>16)&255,(w>>>24)&255); } return Buffer.from(out.slice(0,n)); }
function ctrlIn(setup,wlen){ st.fifo[0]=[]; sendSetup(setup); let got=Buffer.alloc(0); let guard=0;
 while(got.length<wlen && guard++<10){
   // wait for FIFO data or TXFEMP pending
   for(let i=0;i<3;i++) run(2);
   const need=Math.min(64,wlen-got.length);
   if((st.fifo[0]?.length||0)>0 || ((regs.get(0x50000910)>>>0)&0x7f)>0){
     const chunk=takeFifo(0,need); got=Buffer.concat([got,chunk]); ackIn(0);
   } else if(regs.get(0x50000834)&1){ ackIn(0); } else { run(2); }
 }
 // status OUT
 const stt=b.e.mem_read(core(),0x20)[0xe];
 if(stt===5){ regs.set(0x50000b08,(regs.get(0x50000b08)??0)|1); st.pendOut|=1<<16; raiseUsb(0x80000); run(3); }
 return got;
}
function ctrlNoData(setup){ sendSetup(setup); let stt=b.e.mem_read(core(),0x20)[0xe];
 if(stt===4){ // status IN
   if(regs.get(0x50000834)&1){} // TXFEMP auto
   run(3); ackIn(0);
 } else if(stt===5){ // status OUT
   regs.set(0x50000b08,(regs.get(0x50000b08)??0)|1); st.pendOut|=1<<16; raiseUsb(0x80000); run(3);
 }
 return stt;
}
// reset + enumdone
raiseUsb(0x800); run(5);
raiseUsb(0x1000); run(10);
console.log('after enumdone state',b.e.mem_read(core(),0x20)[0xd], 'mps',u32(core()+0x40));
const show=(name,buf)=>console.log(name,buf.length,buf.toString('hex'));
show('dev',ctrlIn([0x80,0x06,0x00,0x01,0x00,0x00,0x12,0x00],18));
show('cfg9',ctrlIn([0x80,0x06,0x00,0x02,0x00,0x00,0x09,0x00],9));
show('cfg',ctrlIn([0x80,0x06,0x00,0x02,0x00,0x00,0x65,0x00],0x65));
show('str0',ctrlIn([0x80,0x06,0x00,0x03,0x00,0x00,0x04,0x00],4));
show('str1',ctrlIn([0x80,0x06,0x01,0x03,0x09,0x04,0xff,0x00],0x20));
console.log('log tail',st.log.slice(-50).join(' | '));
console.log('after desc state',b.e.mem_read(core(),0x20)[0xd].toString(),b.e.mem_read(core(),0x20)[0xe].toString(),'lastErr',b.lastError);
