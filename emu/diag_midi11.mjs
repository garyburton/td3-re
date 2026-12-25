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
 const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
 for(let i=0;i<150;i++)b.runCycles(UNIT);
 return {b,run};
}
const gate=b=>((b.gpio[1].octl>>>5)&1);
function test(gap, pre=0, holdoff=30){
 const {b,run}=fresh();
 for(let i=0;i<pre;i++)run(1);
 if(pre===0){}
 let t=0;
 b.midiRx([0x90,0x3c,0x64]); run(1);
 // wait until gate on
 let d1=0; while(!gate(b) && d1<50){run(1);d1++;} 
 run(holdoff);
 const tOff=t+ (holdoff+ d1); // not exact; just run gap units after noteoff
 b.midiRx([0x80,0x3c,0]); run(1);
 let g0=gate(b);
 run(gap);
 b.midiRx([0x90,0x3e,0x64]); run(1);
 let d2=0; while(!gate(b) && d2<50){run(1);d2++;}
 console.log('pre',pre,'gap',gap,'d1',d1,'d2',d2,'gateAfterOff1',g0,'led',b.ledWord.toString(16));
}
for(const gap of [1,5,10,20,29,30,31,40,50,60,69,70,80,100]) test(gap);
for(const pre of [0,1,2,3,4,5,6,7,8,9]) test(30,pre);
