import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const ee=new Uint8Array(fs.readFileSync('/workspace/td3-base/traces/track_fixture.bin'));
const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap))); b.eeprom=ee;
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0xc00;
for(let i=0;i<150;i++)b.runCycles(84000);
b.setKey(1,1); for(let i=0;i<250;i++)b.runCycles(84000); b.setKey(1,0); for(let i=0;i<80;i++)b.runCycles(84000);
// now at script u=330; advance to u=995
for(let i=0;i<665;i++)b.runCycles(84000);
const ev=[]; let cyc=0;
const mark=(n)=>ev.push([cyc,n]);
for(const [a,n] of [[0x08008004,'STEP'],[0x08007e04,'NOTEON'],[0x08007e58,'LEGON'],[0x08008c2c,'T14ISR'],[0x0800767c,'CVSET'],[0x08007dd0,'LEGATO'],[0x08007ca4,'HALF'],[0x08008bc0,'T13ISR']]){
  for(let k=0;k<2;k++){try{b.e.hook_add(uc.HOOK_CODE,()=>mark(n),null,a+k,a+k);}catch(e){}}
}
for(let i=0;i<60*100;i++){b.runCycles(840); cyc+=840;}
// base time: script u=330 at cyc start? we've run 665 units after 330 =>995; then 15 units fine => cyc0 corresponds script u=995
for(const e of ev) console.log((995+e[0]/84000).toFixed(4), e[1]);
