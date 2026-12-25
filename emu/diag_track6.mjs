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
const funcs = fs.readFileSync('/workspace/td3-re/ghidra_out/functions.tsv','utf8').trim().split('\n').map(l=>{const p=l.split('\t');return {a:parseInt(p[0],16),n:p[1]};}).sort((x,y)=>x.a-y.a);
const fnOf=(pc)=>{let r='?';for(const f of funcs){if(f.a<=pc)r=f.n;else break;}return r;};
const boot=fs.readFileSync('/workspace/td3-base/traces/boot_eeprom.bin');
function mk(modeAdc,ga=0xe00,trackMode=0){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));const ee=new Uint8Array(65536).fill(0xff);ee.set(boot);const base=0x1000+trackMode*0x100;ee.set([0x40,0x01,0x12,0x03,0x04],base);ee[base+0xfa]=4;b.eeprom=ee;b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const st=(b)=>`mode=${u8(b,0x200003d4)} act=${u32(b,0x20000428)} 380=${u32(b,0x20000380)} 384=${u32(b,0x20000384)} 3cc=${u32(b,0x200003cc)} 444=${u32(b,0x20000444)} pos=${u32(b,0x20000418)} c=[${u32(b,0x20000c00)},${u32(b,0x20000c04)},${u32(b,0x20000c08)}] mask=${str(b,0x20000c50,32)} be4=${str(b,0x20000be4,0x14)} bf8=${str(b,0x20000bf8,0x20)} 404=${u32(b,0x20000404)} len=${u8(b,0x20000d8c+0xfa)} t=${str(b,0x20000d8c,10)}`;
console.log('== stopped TRACK WRITE: FUNCTION+white, DEL, INS on fixture [40,01,12,03]');
{
  const b=mk(0xc00); const writes=[];
  b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,a,sz,v)=>{a=Number(a)>>>0;const pc=(b.e.reg_read_i32(uc.ARM_REG_PC)>>>0)&~1;if(a>=0x20000c00&&a<=0x20000c0b) writes.push(`w[${a.toString(16)}]=${(Number(v)>>>0).toString(16)} @${fnOf(pc)}`);},null,0x20000c00,0x20000c0b);
  const p=(t)=>console.log(t,'\n ',st(b),writes.length?('\n  cwrites: '+writes.splice(0,8).join(' | ')):'');
  p('start');
  b.setKey(3,1); pump(b,50); p('FUNC down');
  tap(b,8,60,60); p('FUNC+E(key8) tap');
  b.setKey(3,0); pump(b,60); p('FUNC up');
  b.setKey(3,1); pump(b,50); tap(b,5,60,60); b.setKey(3,0); pump(b,60); p('FUNC+DEL(key5)');
  p('mid');
  b.setKey(3,1); pump(b,50); tap(b,8,60,60); p('FUNC+E(key8) again');
  tap(b,7,60,60); b.setKey(3,0); pump(b,60); p('FUNC+E then FUNC+INS(key7)');
}
console.log('== playing TRACK WRITE: plain white E writes c00?');
{
  const b=mk(0xc00); const writes=[];
  b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,a,sz,v)=>{a=Number(a)>>>0;const pc=(b.e.reg_read_i32(uc.ARM_REG_PC)>>>0)&~1;if(a>=0x20000c00&&a<=0x20000c0b) writes.push(`w[${a.toString(16)}]=${(Number(v)>>>0).toString(16)} @${fnOf(pc)}@${pc.toString(16)}`);},null,0x20000c00,0x20000c0b);
  b.setKey(1,1); pump(b,250); b.setKey(1,0); pump(b,50);
  console.log('playing?', st(b));
  tap(b,8,60,60);
  console.log('after E', st(b), '\n  cwrites:', writes.join(' | '));
}
