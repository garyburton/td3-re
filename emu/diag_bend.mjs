import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require=createRequire(import.meta.url); const MUnicorn=require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js'); const uc=await MUnicorn();
const b=new TD3Board(uc); b.init(fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin'),{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json','utf8')))));
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600;
for(let i=0;i<150;i++)b.runCycles(84000);
const u32=a=>(b.e.mem_read(a,4).reduce((o,x,i)=>o|(x<<(8*i)),0))>>>0;
function dump(tag){ console.log(tag,'cv',u32(0x40000034).toString(16),'struct', [0,4,8,0xc,0x10,0x14,0x18,0x1c,0x20,0x24,0x28,0x2c,0x30].map(o=>u32(0x200004c0+o).toString(16)).join(' ')); }
function unit(n=1){ for(let i=0;i<n;i++) b.runCycles(84000); }
function rx(hex){ b.midiRx(hex.split(' ').map(x=>parseInt(x,16))); }
dump('boot'); unit(20);
rx('90 3c 64'); unit(5); dump('note');
for (const s of ['E0 00 40','E0 7f 7f','E0 00 00','E0 00 40']) { rx(s); unit(5); dump(s); }
rx('90 3c 00'); unit(5); dump('off');
