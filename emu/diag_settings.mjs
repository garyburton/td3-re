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
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600; // pattern play
for(let i=0;i<150;i++)b.runCycles(UNIT);
function ram(){return Uint8Array.from(b.e.mem_read(0x20000000,0x8000));}
function diff(a,b){const o=[];for(let i=0;i<a.length;i++)if(a[i]!==b[i])o.push([0x20000000+i,a[i],b[i]]);return o;}
function run(n){for(let i=0;i<n;i++)b.runCycles(UNIT);}
function snapshotEE(){return Uint8Array.from(b.eeprom);}
function combo(keys, hold=300, gap=80){for(const k of keys)b.setKey(k,1);run(hold);for(const k of keys)b.setKey(k,0);run(gap);}
let r0=ram(), e0=snapshotEE();
combo([3,10]); // FUNCTION + CH
let r1=ram(), e1=snapshotEE();
console.log('FUNCTION+CH ramdiff',diff(r0,r1).map(([a,o,n])=>[a.toString(16),o,n]).slice(0,40));
console.log('FUNCTION+CH eediff',diff(e0,e1).map(([a,o,n])=>[a.toString(16),o,n]).slice(0,40));
combo([3,10]); // again
let r2=ram(), e2=snapshotEE();
console.log('FUNCTION+CH2 ramdiff',diff(r1,r2).map(([a,o,n])=>[a.toString(16),o,n]).slice(0,20));
console.log('FUNCTION+CH2 eediff',diff(e1,e2).map(([a,o,n])=>[a.toString(16),o,n]).slice(0,20));
combo([22,23], 400, 100); // BACK + WRITE/NEXT
let r3=ram(), e3=snapshotEE();
console.log('BACK+WN ramdiff',diff(r2,r3).map(([a,o,n])=>[a.toString(16),o,n]).slice(0,60));
console.log('BACK+WN eediff',diff(e2,e3).map(([a,o,n])=>[a.toString(16),o,n]).slice(0,60));
console.log('led',b.ledWord.toString(16));
