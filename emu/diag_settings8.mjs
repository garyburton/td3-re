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
function key(k,hold=100,gap=60){combo([k],hold,gap);}
function ee(){return Buffer.from(b.eeprom.slice(0x3080,0x308c)).toString('hex');}
function st(l){console.log(l,b.ledWord.toString(16),ee());}
combo([3,10],250,80);
key(4);key(6); st('out12');
key(4); st('then key4 only');
run(9800); st('after 9800');
run(1000); st('after timeout?');
// reset via fn+ch enter and out12 again
combo([3,10],250,80); st('enter?');
key(4);key(6); st('out12 again');
key(4); key(16); st('1 then8'); // out max16 -> ?
key(4); key(17); st('1 then9'); // ?
key(18); st('0 alone');
// start/stop MIDI channel test
combo([3,10],250,80); st('close?');
combo([1],280,80); b.midiTx.length=0; run(600); st('playing');
b.midiTx.length=0; combo([1],280,80); run(100);
console.log('stop midi',b.midiTx.slice(-10).map(x=>x.toString(16)));
