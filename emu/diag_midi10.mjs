import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
function fresh(){
 const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
 b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600;
 const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
 for(let i=0;i<20;i++)b.runCycles(UNIT);
 b.midiRx([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x1b,0x01,0xf7]);run(30);
 return {b,run};
}
function dump(b,label){
 const m=Buffer.from(b.e.mem_read(0x20001420,0x50));
 const p=Buffer.from(b.e.mem_read(0x2000048c,0x20));
 const q=Buffer.from(b.e.mem_read(0x20000418,0x60));
 const flds=[0xc,0x10,0x1c,0x20,0x48].map(o=>`${o.toString(16)}=${m[o]}`);
 const p2=[0xc,0x10,0x14,0x2c].map(o=>`${o.toString(16)}=${p[o]}`);
 console.log(label,'s['+flds.join(',')+']','p['+p2.join(',')+']', 'led='+b.ledWord.toString(16),'cv='+(b.timers[0x40000000].chcv[0]>>>0).toString(16),'g='+((b.gpio[1].octl>>>5)&1));
}
// remote FA+F8
{
 const {b,run}=fresh(); b.midiTx.length=0;
 dump(b,'R0'); b.midiRx([0xfa]);run(20); dump(b,'R FA');
 for(let i=1;i<=5;i++){ b.midiRx([0xf8]);run(20); dump(b,'R F8#'+i); }
}
// START key + FA + F8
{
 const {b,run}=fresh();
 dump(b,'S0'); b.setKey(1,1);run(250);b.setKey(1,0);run(80); dump(b,'S START');
 b.midiRx([0xfa]);run(20); dump(b,'S FA');
 for(let i=1;i<=5;i++){ b.midiRx([0xf8]);run(20); dump(b,'S F8#'+i); }
}
