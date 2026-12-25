import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json','utf8'));
const ee=new Uint8Array(fs.readFileSync('/workspace/td3-base/traces/track_fixture.bin'));
const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap))); b.eeprom=ee;
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x900;
for(let i=0;i<150;i++)b.runCycles(84000);
const marks=[]; let base=null;
for(const [addr,n] of [[0x08008bc0,'T13ISR'],[0x08008004,'STEP'],[0x08008c2c,'T14ISR']]){
  for(let k=0;k<2;k++){try{b.e.hook_add(uc.HOOK_CODE,()=>{ if(n==='T13ISR'||n==='STEP') marks.push([b.insnTotal,n]); },null,addr+k,addr+k);}catch(e){}}
}
// start
b.setKey(1,1); for(let i=0;i<250;i++)b.runCycles(84000); b.setKey(1,0); for(let i=0;i<80;i++)b.runCycles(84000);
// run 1500 units
for(let i=0;i<1500;i++)b.runCycles(84000);
const t0=marks[0][0];
const t13=marks.filter(m=>m[1]==='T13ISR').map(m=>(m[0]-t0)/84000);
const step=marks.filter(m=>m[1]==='STEP').map(m=>(m[0]-t0)/84000);
console.log('t13 count',t13.length,'first',t13.slice(0,5),'last',t13.slice(-3));
let sum=0; for(let i=1;i<t13.length;i++) sum+=t13[i]-t13[i-1];
console.log('mean period',sum/(t13.length-1),'span',t13[t13.length-1]-t13[0],'n',t13.length-1);
console.log('step times',step.slice(0,10));
