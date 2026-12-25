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
b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600;
for(let i=0;i<150;i++)b.runCycles(UNIT);
function run(n){for(let i=0;i<n;i++)b.runCycles(UNIT);}
function combo(keys, hold=300, gap=80){for(const k of keys)b.setKey(k,1);run(hold);for(const k of keys)b.setKey(k,0);run(gap);}
function key(k,hold=120,gap=80){combo([k],hold,gap);}
function ee(){return Buffer.from(b.eeprom.slice(0x3080,0x308c)).toString('hex');}
function out(){return {led:b.ledWord.toString(16),ee:ee(),f4:b.e.mem_read(0x200004f4,1)[0]};}
console.log('start',out());
combo([3,10],250,80);
console.log('enter',out());
key(4);key(11); console.log('1 then5',out()); // 15?
key(6); console.log('then2 alone',out());
key(17); console.log('DOWN 9',out());
key(4);key(18); console.log('1 then0',out());
key(4);key(15); console.log('1 then7',out());
key(21); console.log('slide in',out());
key(4);key(6); console.log('in12',out());
key(15); console.log('then7 alone in',out());
key(4);key(18); console.log('in10?',out());
key(4);key(8); console.log('in13?',out());
// timeout from last digit: wait 9500 then 600
run(9500); console.log('in +9500',out());
run(700); console.log('in +10200',out());
