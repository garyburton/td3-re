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
function st(label){
  const ee=b.eeprom.slice(0x3080,0x308c);
  console.log(label,'led',b.ledWord.toString(16),'ee3080',Buffer.from(ee).toString('hex'),'ram4e8',Buffer.from(b.e.mem_read(0x200004e8,0x28)).toString('hex'));
}
st('start');
combo([3,10],250,80); st('fn+ch');
// out channel 12: 1 then 2
key(4); key(6); st('out12');
// slide -> in
key(21); st('slide');
key(4); key(6); st('in12');
// accent -> out
key(19); st('accent');
// slide -> in, set omni 17: 1 then 7 (key15)
key(21); key(4); key(15); st('in17');
// wait for timeout 3s = 6000 units? check closing
run(200); st('after 200u');
run(5800); st('after 6000u');
