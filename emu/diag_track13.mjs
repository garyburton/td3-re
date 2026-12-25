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
b.midiTx.length=0;
const ev=[]; let cyc=0;
const mark=(n)=>ev.push([cyc,n]);
for(const [addr,n] of [[0x08004fd8,'KEYH'],[0x080037c4,'CMD'],[0x08005f58,'START'],[0x08003920,'LOADPAT'],[0x080034ac,'TRKAPPLY'],[0x08007c28,'SETSEL'],[0x08003ae8,'EEREAD'],[0x080066f8,'MIDISEND'],[0x08007e04,'NOTEON']]){
  for(let k=0;k<2;k++){try{b.e.hook_add(uc.HOOK_CODE,()=>mark(n),null,addr+k,addr+k);}catch(e){}}
}
b.setKey(1,1);
// run 400 units in 840-cycle steps (0.01 unit) and log events
const slash=[]; let lastLen=0;
for(let i=0;i<40000;i++){
  b.runCycles(840); cyc+=840;
  if(ev.length>lastLen){ for(let j=lastLen;j<ev.length;j++) slash.push(`${(ev[j][0]/84000).toFixed(3)} ${ev[j][1]}`); lastLen=ev.length; }
  if(cyc>162*84000+84000) { if(i>0 && cyc>163*84000) break; }
}
console.log('events around start:');
console.log(ev.filter(e=>e[0]>=150*84000&&e[0]<=163*84000).map(e=>`${(e[0]/84000).toFixed(4)} ${e[1]}`).join('\n'));
