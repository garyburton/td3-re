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
function ee(){return Uint8Array.from(b.eeprom);}
function eediff(a,c){const o=[];for(let i=0;i<a.length;i++)if(a[i]!==c[i])o.push(`${i.toString(16)}:${a[i].toString(16)}->${c[i].toString(16)}`);return o;}
function state(label){
  const ram=Uint8Array.from(b.e.mem_read(0x200004d0,0x60));
  console.log(label,'led',b.ledWord.toString(16),'ram4d0',Buffer.from(ram).toString('hex'));
}
let e0=ee(); state('start');
// FUNCTION+CH
combo([3,10],250,80); state('FN+CH');
key(4); // digit 1
let e1=ee(); console.log('after digit1 eediff',eediff(e0,e1)); state('digit1');
key(6); // digit 2 -> channel12
let e2=ee(); console.log('after digit2 eediff',eediff(e1,e2)); state('digit2');
key(21); // SLIDE -> channel-in
state('slide');
key(4); // digit1 in-channel?
let e3=ee(); console.log('after in digit1 eediff',eediff(e2,e3)); state('in1');
key(21); // slide again maybe switches?
state('slide2');
key(19); // accent -> channel-out?
state('accent');
// sync menu from clean state? continue: exit channel maybe WN? press START? Try FN+CH again to close?
combo([3,10],250,80); state('FN+CH close');
// BACK+WN
combo([22,23],300,80); state('BACK+WN');
key(4); // selector1 INT
let e4=ee(); console.log('sync key1 eediff',eediff(e3,e4)); state('sync1');
key(6); // selector2 MIDI
let e5=ee(); console.log('sync key2 eediff',eediff(e4,e5)); state('sync2');
key(11); // selector5 1PPs
let e6=ee(); console.log('sync key5 eediff',eediff(e5,e6)); state('sync5');
