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
const str = (b, a, n) => Buffer.from(b.e.mem_read(a, n)).toString('hex');
function mk(modeAdc){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.adcChannels[0]=1527;b.adcChannels[1]=0x400;b.adcChannels[2]=modeAdc;for(let i=0;i<200;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const st=(b)=>`mode=${u8(b,0x200003d4)} ui=${u8(b,0x20000364)} 380=${u32(b,0x20000380)} 384=${u32(b,0x20000384)} 388=${u32(b,0x20000388)} 3cc=${u32(b,0x200003cc)} slot=${u32(b,0x200003f4)} sec=${u8(b,0x20000365)} 404=${u32(b,0x20000404)} 408=${u32(b,0x20000408)} 4f4=${u32(b,0x200004f4)} 4fc=${u32(b,0x200004fc)} tracklen=${u8(b,0x20000d8c+0xfa)} track0=${str(b,0x20000d8c,12)}`;
const hooks=[];
function mkH(){const b=mk(0xc00);const log=[];for(const [lo,hi,name] of [[0x20000d8c,0x20000e88,'TRK'],[0x20000360,0x200003f0,'FLG'],[0x20000400,0x20000500,'ST2']]){
  b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,addr,sz,val)=>{addr=Number(addr)>>>0;log.push(`${name} w[${addr.toString(16)}]=${(Number(val)>>>0).toString(16)}`);},null,lo,hi);}
  return {b,log};}
console.log('== enter TRACK WRITE (mode adc 0xc00)');
{const b=mk(0xc00);console.log(st(b));}
console.log('== TRACK PLAY (0x900)');
{const b=mk(0x900);console.log(st(b));}
console.log('== Stock flow in TRACK WRITE');
{
  const b=mk(0xc00); const ee0=Buffer.from(b.eeprom);
  const p=(label)=>console.log(label,'\n ',st(b),'eeDiff', b.eeprom.reduce((n,v,i)=>n+(v!==ee0[i]?1:0),0));
  p('start');
  tap(b,4,60,60); p('tap C(key4)');
  tap(b,19,60,60); p('tap ACCENT(section A)');
  tap(b,21,60,60); p('tap SLIDE(section B)');
  b.setKey(23,1); pump(b,250); b.setKey(23,0); pump(b,100); p('hold WN 250');
  tap(b,4,60,60); p('tap C again');
  b.setKey(23,1); pump(b,250); b.setKey(23,0); pump(b,100); p('hold WN again');
  tap(b,6,60,60); p('tap D slot1');
  b.setKey(3,1); pump(b,40); tap(b,10,60,60); b.setKey(3,0); pump(b,60); p('FUNCTION+key10');
  b.setKey(3,1); pump(b,40); tap(b,5,60,60); b.setKey(3,0); pump(b,60); p('FUNCTION+key5');
  b.setKey(3,1); pump(b,40); tap(b,7,60,60); b.setKey(3,0); pump(b,60); p('FUNCTION+key7');
  tap(b,10,60,60); p('plain key10');
  tap(b,12,60,60); p('plain key12');
  tap(b,14,60,60); p('plain key14');
}
