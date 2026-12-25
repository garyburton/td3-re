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
function mk(modeAdc,ga=0xe00){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));const ee=new Uint8Array(65536).fill(0xff);ee.set(boot);const base=0x1000;ee.set([0x40,0x01,0x12,0x03,0x04],base);ee[base+0xfa]=4;b.eeprom=ee;b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<150;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
{
  const b=mk(0xc00); const log=[];
  for (const [lo,hi,nm] of [[0x20000418,0x2000041f,'POS'],[0x20000440,0x2000044b,'T'],[0x2000055c,0x2000055f,'55c'],[0x20000378,0x2000037f,'378']]) {
    b.e.hook_add(uc.HOOK_MEM_WRITE,(h,ty,a,sz,v)=>{a=Number(a)>>>0;const pc=(b.e.reg_read_i32(uc.ARM_REG_PC)>>>0)&~1;log.push(`${nm} w[${a.toString(16)}]=${(Number(v)>>>0).toString(16)} @${fnOf(pc)}@${pc.toString(16)}`);},null,lo,hi);
  }
  b.setKey(3,1); pump(b,50);
  tap(b,8,60,60);
  b.setKey(3,0); pump(b,60);
  console.log('FUNC+E log:\n', log.join('\n'));
  console.log('pos',u32(b,0x20000418));
}
console.log('== insert with pending selection from play');
{
  const b=mk(0xc00);
  // play, select E+SLIDE, stop
  b.setKey(1,1); pump(b,250); b.setKey(1,0); pump(b,80);
  tap(b,8,60,60); tap(b,21,60,60);
  console.log('playing selected:', `c=[${u32(b,0x20000c00)},${u32(b,0x20000c04)},${u32(b,0x20000c08)}] 384=${u32(b,0x20000384)} bf8=${str(b,0x20000bf8,0x14)}`);
  b.setKey(1,1); pump(b,220); b.setKey(1,0); pump(b,80);
  console.log('stopped act',u32(b,0x20000428), `c=[${u32(b,0x20000c00)},${u32(b,0x20000c04)},${u32(b,0x20000c08)}] 384=${u32(b,0x20000384)} pos=${u32(b,0x20000418)}`);
  b.setKey(3,1); pump(b,50); tap(b,11,60,60); tap(b,7,60,60); b.setKey(3,0); pump(b,60);
  console.log('after FUNC+G + FUNC+INS:', `pos=${u32(b,0x20000418)} len=${u8(b,0x20000d8c+0xfa)} t=${str(b,0x20000d8c,10)} ee1600=${Buffer.from(b.eeprom.slice(0x1600,0x160a)).toString('hex')}`);
}
