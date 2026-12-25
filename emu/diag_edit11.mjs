import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT = 84000;
const u32 = (b, a) => b.u32(a) >>> 0;
const u8 = (b, a) => b.e.mem_read(a, 1)[0];
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0] = 1527; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x200;
for (let i = 0; i < 150; i++) b.runCycles(UNIT);
function pump(n){for(let i=0;i<n;i++)b.runCycles(UNIT);}
function pat() {
  const p = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  const pitches = [...p.slice(1, 17)].map(x => x.toString(16).padStart(2, '0')).join(' ');
  const acc = [...p.slice(0x11, 0x21)].map(x => x ? '1' : '.').join('');
  const sl = [...p.slice(0x21, 0x31)].map(x => x ? '1' : '.').join('');
  return `ui=${u8(b,0x20000364)} curN=${u32(b,0x20000474)} 37c=${u32(b,0x2000037c)} dirty=${u32(b,0x20000408)} cv=0x${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} gate=${(b.gpio[1].octl>>>5)&1} acc=${((b.gpio[1].octl>>>3)&1)===0?1:0}\n  P: ${pitches}\n  A: ${acc}\n  S: ${sl}`;
}
const key=(id,h,g)=>{b.setKey(id,1);pump(h);b.setKey(id,0);pump(g);};
const log=(t)=>console.log('==',t,'\n'+pat());
log('start');
key(2,60,60); log('pitch');
key(4,60,60); log('C');
key(6,60,60); log('D');
key(8,60,60); log('E');
key(13,60,60); log('A(key13)');
b.setKey(23,1); pump(40); log('WN down');
key(19,60,60); log('WN+acc1');
key(19,60,60); log('WN+acc2');
key(21,60,60); log('WN+sl');
b.setKey(23,0); pump(60); log('WN up');
key(3,100,100); log('FUNC');
