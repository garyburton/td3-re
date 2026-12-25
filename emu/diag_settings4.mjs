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
function led(){return b.ledWord.toString(16);}
function state(){return {led:led(),ee:ee(),f4:b.e.mem_read(0x200004f4,1)[0],ram450:b.e.mem_read(0x20000450,1)[0],ram438:b.e.mem_read(0x20000438,1)[0],ram464:b.e.mem_read(0x20000464,1)[0]};}
// set out channel 12 then close, start pattern play
combo([3,10],250,80); key(4); key(6); console.log('out12',state());
combo([3,10],250,80); console.log('closed',state());
b.midiTx.length=0;
combo([1],300,80);
run(500);
console.log('after start midi',b.midiTx.slice(0,20).map(x=>x.toString(16)), 'led',led());
combo([1],300,80); // stop
// sync page LEDs over time
console.log('--- sync page');
combo([22,23],300,80);
console.log('enter',state());
for(let i=0;i<12;i++){run(600);console.log('t+'+(600*(i+1)),led(),b.e.mem_read(0x20000398,4)[1]?.toString?.(16));}
// press selector2 MIDI then selector5 1PPs
key(6); console.log('sel2',state()); key(11); console.log('sel5',state());
for(let i=0;i<8;i++){run(600);console.log('after sel t+'+(600*(i+1)),led());}
