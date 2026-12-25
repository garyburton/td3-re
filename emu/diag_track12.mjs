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
const t0=b.insnTotal;
const ev=[];
const mark=(name)=>ev.push({cy:Number(b.insnTotal-t0),n:name});
for(const [addr,n] of [[0x08004fd8,'KEYH'],[0x080037c4,'CMD'],[0x08005f58,'START'],[0x08009350,'STOP'],[0x08003920,'LOADPAT'],[0x08008004,'STEP'],[0x08008f8c,'WINPREV'],[0x080034ac,'TRKAPPLY'],[0x08007c28,'SETSEL'],[0x08005e74,'WHITE'],[0x08007a90,'SEL'],[0x080034e8,'DEL'],[0x08004bac,'INS'],[0x08004d10,'POS'],[0x08008c2c,'T14'],[0x08007ca4,'HALF'],[0x08007dd0,'LEGATO']]){
  for(let k=0;k<2;k++){const a=addr+k; try{b.e.hook_add(uc.HOOK_CODE,()=>mark(n),null,a,a);}catch(e){}}
}
let u=0; function run(n){for(let i=0;i<n;i++){b.runCycles(UNIT); u++;}}
for(const raw of fs.readFileSync('/workspace/td3-base/traces/track_write.script','utf8').split('\n')){
  const line=raw.split('#')[0].trim(); if(!line) continue; const p=line.split(/\s+/);
  if(p[0]==='key'){b.setKey(+p[1],1);run(+p[2]);b.setKey(+p[1],0);run(+p[3]);}
  else if(p[0]==='down') b.setKey(+p[1],1);
  else if(p[0]==='up') b.setKey(+p[1],0);
  else if(p[0]==='wait') run(+p[1]);
}
// unit = 84000; compute keyh times in units float
const keyh=ev.filter(e=>e.n==='KEYH').map(e=>e.cy/UNIT);
console.log('KEYH count',keyh.length,'first',keyh.slice(0,5),'last',keyh.slice(-5));
const gaps=[]; for(let i=1;i<keyh.length;i++){const d=keyh[i]-keyh[i-1]; if(Math.abs(d-10)>0.001) gaps.push([i,keyh[i-1].toFixed(3),keyh[i].toFixed(3),d.toFixed(3)]);}
console.log('non-10 KEYH gaps', gaps.length, gaps.slice(0,30));
const other=ev.filter(e=>e.n!=='KEYH'&&e.n!=='LEGATO'&&e.n!=='HALF'&&e.n!=='T14'&&e.n!=='STEP'&&e.n!=='SETSEL');
const seen={}; const filt=[];
for(const e of other){ if(e.n==='LOADPAT'||e.n==='START'||e.n==='STOP'||e.n==='WINPREV'||e.n==='DEL'||e.n==='INS'||e.n==='POS'||e.n==='SEL'||e.n==='WHITE'){filt.push(`${e.n}@${(e.cy/UNIT).toFixed(3)}`);} }
console.log(filt.slice(0,80).join(' | '));
