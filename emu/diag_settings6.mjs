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
function st(l){console.log(l, b.ledWord.toString(16), ee(), 'f4',b.e.mem_read(0x200004f4,1)[0]);}
st('start');
combo([22,23],300,80); st('enter sync');
for(const [k,n] of [[4,'INT'],[6,'MIDI'],[8,'USB'],[9,'TRIG'],[11,'1PPs'],[13,'2PPQ'],[15,'24PPQ'],[16,'48PPQ']]){
  key(k,80,20); st('sel '+n);
}
// wait for close (3s from last select)
run(5900); st('+5900'); run(300); st('+6200');
// test sync while running: start pattern play with INT etc, then BACK+WN
// restore source INT maybe sync again
combo([22,23],300,80); key(4,80,20); run(6200); st('source back INT?');
b.midiTx.length=0; combo([1],300,80); run(400); console.log('running midi', b.midiTx.slice(0,8).map(x=>x.toString(16)));
// try BACK+WN while running
combo([22,23],300,80); st('back+wn running');
