import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT = 84000;
const u8 = (b, a) => b.e.mem_read(a, 1)[0];
const u32 = (b, a) => b.u32(a) >>> 0;
function mk(){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.adcChannels[0]=1527;b.adcChannels[1]=0x400;b.adcChannels[2]=0x200;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const led=(b)=>'0x'+(b.ledWord>>>0).toString(16);
const whites=[4,6,8,9,11,13,15,16];
console.log('== FUNCTION page LED per slot/section');
{
  const b=mk();
  for (let s=0;s<8;s++){
    tap(b,whites[s],30,30);
    b.setKey(3,1); pump(b,40);
    const a=led(b);
    b.setKey(3,0); pump(b,40);
    console.log('slot',s,'Fpage',a,'normal',led(b));
  }
  tap(b,21,60,60); // section B
  tap(b,whites[0],30,30);
  b.setKey(3,1); pump(b,40); console.log('sectionB slot0 Fpage',led(b)); b.setKey(3,0); pump(b,40);
}
console.log('== key held LED bits in pitch mode');
{
  const b=mk(); tap(b,2,60,60); const base=b.ledWord>>>0; console.log('pitch base',led(b));
  for (let id=4; id<=16; id++){
    b.setKey(id,1); pump(b,40);
    const l=b.ledWord>>>0;
    console.log('key',id,'led', '0x'+l.toString(16), 'add', '0x'+((l^base)>>>0).toString(16));
    b.setKey(id,0); pump(b,60);
  }
}
console.log('== key4 press/release timeline in pitch mode');
{
  const b=mk(); tap(b,2,60,60); b.midiTx.length=0;
  const cvBase=b.timers[0x40000000].chcv[0];
  let last='';
  const st=(label)=>{
    const s=`led=${led(b)} gate=${(b.gpio[1].octl>>>5)&1} k4=${u8(b,0x20000b44)} key0=${u8(b,0x20000b24)} midi=${b.midiTx.map(x=>x.toString(16)).join(' ')} cv=${(b.timers[0x40000000].chcv[0]>>>16)} inK4=${u8(b,0x20000c60)}`;
    if(s!==last){console.log(label,s);last=s;}
    b.midiTx.length=0;
  };
  // accurate view: record midi every unit
  let u=0;
  const step=(n=1)=>{for(let i=0;i<n;i++){b.runCycles(UNIT);u++;const s=`u${u} led=${led(b)} gate=${(b.gpio[1].octl>>>5)&1} k4=${u8(b,0x20000b44)} midi=${b.midiTx.map(x=>x.toString(16)).join(' ')}`;if(s.replace(/u\d+ /,'')!==last){console.log(s);last=s.replace(/u\d+ /,'');}b.midiTx.length=0;}};
  b.setKey(4,1); step(40);
  b.setKey(4,0); step(40);
}
