import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
const u8=(b,a)=>b.e.mem_read(a,1)[0];
const u32=(b,a)=>b.u32(a)>>>0;
const str=(b,a,n)=>Buffer.from(b.e.mem_read(a,n)).toString('hex');
function mk(ga,modeAdc=0xc00){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<200;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const st=(b)=>`mode=${u8(b,0x200003d4)} ui=${u8(b,0x20000364)} grp=${u8(b,0x200003e4)} trk=${u32(b,0x200003f4)} grpB=${u32(b,0x200003f8)} 3fc=${u32(b,0x200003fc)} 380=${u32(b,0x20000380)} 384=${u32(b,0x20000384)} 3cc=${u32(b,0x200003cc)} slot=${u32(b,0x20000be4+4)} sec=${u8(b,0x20000be4+0x10)} 404=${u32(b,0x20000404)} pos=${u32(b,0x20000418)} c00=${u32(b,0x20000c00)} c04=${u32(b,0x20000c04)} c08=${u32(b,0x20000c08)} trklen=${u8(b,0x20000d8c+0xfa)} trk0=${str(b,0x20000d8c,8)}`;
console.log('== knob ADC -> track/group in TRACK WRITE');
for (const ga of [0x100,0x400,0x600,0x800,0xa00,0xc00,0xe00]) {
  const b=mk(ga); console.log(ga.toString(16), st(b));
}
console.log('== knob ADC -> pattern group in PATTERN WRITE');
for (const ga of [0x100,0x400,0x600,0x800,0xa00,0xc00,0xe00]) {
  const b=mk(ga,0x200); console.log(ga.toString(16), st(b));
}
console.log('== track write key2 PITCH hold / CLEAR / white key / WN flow (group 0x100)');
{
  const b=mk(0x100); const log=[];
  for (const [lo,hi,name] of [[0x20000d8c,0x20000e88,'TRK'],[0x20000400,0x20000430,'P'], [0x20000c00,0x20000c10,'C']]) {
    b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,a,sz,v)=>{a=Number(a)>>>0;log.push(`${name} w[${a.toString(16)}]=${(Number(v)>>>0).toString(16)}`);},null,lo,hi);
  }
  const ee0=Buffer.from(b.eeprom);
  const p=(t)=>{const d=[];for(let i=0;i<65536;i++) if(b.eeprom[i]!==ee0[i]) d.push(hex(i)+':'+b.eeprom[i].toString(16));console.log(t,'\n ',st(b),'ee',d.slice(0,10).join(',')); if(log.length){console.log('  log:',log.splice(0,14).join(' | '));}};
  function hex(i){return i.toString(16)}
  p('start');
  b.setKey(2,1); pump(b,80); p('hold PITCH 80'); b.setKey(2,0); pump(b,60); p('release PITCH');
  tap(b,0,60,60); p('short CLEAR');
  b.setKey(0,1); pump(b,250); b.setKey(0,0); pump(b,100); p('long CLEAR');
  tap(b,6,60,60); p('tap D white');
  tap(b,21,60,60); p('tap SLIDE(B)');
  b.setKey(23,1); pump(b,200); b.setKey(23,0); pump(b,100); p('hold WN 200');
  b.setKey(1,1); pump(b,250); b.setKey(1,0); pump(b,100); p('START');
  tap(b,8,60,60); tap(b,19,60,60); p('tap E + ACCENT(A) while playing');
  b.setKey(23,1); pump(b,200); b.setKey(23,0); pump(b,100); p('hold WN 200 again');
  b.setKey(2,1); pump(b,60); tap(b,9,60,60); b.setKey(2,0); pump(b,60); p('hold PITCH + tap F');
  b.setKey(23,1); pump(b,200); b.setKey(23,0); pump(b,100); p('hold WN 3rd');
  b.setKey(1,1); pump(b,250); b.setKey(1,0); pump(b,100); p('STOP');
}
