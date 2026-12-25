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
const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap))); b.eeprom=ee;
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0xc00;
for(let i=0;i<150;i++)b.runCycles(UNIT);
b.midiTx.length=0;
let t=0; const ev=[];
const funcs={0x08004fd8:'KEYH',0x080037c4:'CMD',0x08007dd0:'LEGATO',0x080083ac:'STARTSTOP',0x08005f58:'START',0x08009350:'STOP',0x08003920:'LOADPAT',0x08008004:'STEP',0x08008f8c:'WINPREV',0x080034ac:'TRKAPPLY',0x08007c28:'SETSEL',0x08005e74:'WHITE',0x08007a90:'SEL',0x080034e8:'DEL',0x08004bac:'INS',0x08004d10:'POS'};
for(const [a,n] of Object.entries(funcs)){
  for(let k=0;k<2;k++){const addr=Number(a)+(k?1:0); try{b.e.hook_add(uc.HOOK_CODE,()=>{ev.push(`t=${t} ${n}`);},null,addr,addr);}catch(e){}}
}
b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,addr,sz,val)=>{addr=Number(addr)>>>0; if(addr===0x40013828||addr===0x40013804){const pc=(b.e.reg_read_i32(uc.ARM_REG_PC)>>>0)&~1; ev.push(`t=${t} TX ${(Number(val)&0xff).toString(16)} pc=${pc.toString(16)}`);}},null,0x40013804,0x4001382f);
let u=0; function run(n){for(let i=0;i<n;i++){b.runCycles(UNIT); u++; t=u;}}
const lines=fs.readFileSync('/workspace/td3-base/traces/track_write.script','utf8').split('\n');
for(const raw of lines){const line=raw.split('#')[0].trim(); if(!line) continue; const p=line.split(/\s+/);
  if(p[0]==='key'){b.setKey(+p[1],1);run(+p[2]);b.setKey(+p[1],0);run(+p[3]);}
  else if(p[0]==='down') b.setKey(+p[1],1);
  else if(p[0]==='up') b.setKey(+p[1],0);
  else if(p[0]==='wait') run(+p[1]);
}
console.log(ev.filter(e=>/START|STOP|WINPREV|TRKAPPLY|LOADPAT|DEL|INS|POS|SETSEL|SEL|WHITE|LEGATO/.test(e)).filter(e=>{const tt=+e.slice(2).split(' ')[0];return tt>1800||tt<200;}).join('\n'));
