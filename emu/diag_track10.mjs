import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
const ee=new Uint8Array(fs.readFileSync('/workspace/td3-base/traces/track_fixture.bin'));
const b=new TD3Board(uc);
b.init(image,{log:()=>{}});
b.loadState(JSON.parse(JSON.stringify(snap)));
b.eeprom=ee;
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0xc00;
for(let i=0;i<150;i++)b.runCycles(UNIT);
b.midiTx.length=0;
let t=0; const ev=[];
const funcs={0x08004fd8:'KEYH',0x080037c4:'CMD',0x08007dd0:'LEGATO',0x08007ca4:'HALF',0x08007e58:'LEGON',0x080083ac:'STARTSTOP',0x08005f58:'START',0x08009350:'STOP',0x08007c28:'SETSEL',0x08003920:'LOADPAT',0x08008004:'STEP'};
for(const [a,n] of Object.entries(funcs)){
  for(let k=0;k<2;k++){ // patch odd/even? hook exact addr and addr|1
    const addr=Number(a)+(k?1:0);
    try{b.e.hook_add(uc.HOOK_CODE,()=>{ if(t<1250) ev.push(`t=${t} ${n}`); },null,addr,addr);}catch(e){}
  }
}
b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,addr,sz,val)=>{addr=Number(addr)>>>0; if(t<1250 && (addr===0x40013828||addr===0x40013804)){const pc=(b.e.reg_read_i32(uc.ARM_REG_PC)>>>0)&~1; ev.push(`t=${t} TX ${(Number(val)&0xff).toString(16)} pc=${pc.toString(16)}`);}},null,0x40013804,0x4001382f);
let u=0;
function run(n){for(let i=0;i<n;i++){b.runCycles(UNIT); u++; t=u;}}
b.setKey(1,1); run(250); b.setKey(1,0); run(80); run(1000);
// print selected windows
for(const e of ev){
  const tt=Number(e.slice(2).split(' ')[0]);
  if((tt<220)||(tt>=690&&tt<=1160)) console.log(e);
}
