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
function mk(modeAdc,ga=0xe00){const b=new TD3Board(uc);b.init(image,{log:()=>{}});b.loadState(JSON.parse(JSON.stringify(snap)));b.adcChannels[0]=1527;b.adcChannels[1]=ga;b.adcChannels[2]=modeAdc;for(let i=0;i<200;i++)b.runCycles(UNIT);return b;}
const pump=(b,n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT);};
const tap=(b,id,h=60,g=60)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const hold=(b,id,h=220,g=100)=>{b.setKey(id,1);pump(b,h);b.setKey(id,0);pump(b,g);};
const st=(b)=>`mode=${u8(b,0x200003d4)} 380=${u32(b,0x20000380)} 384=${u32(b,0x20000384)} 388=${u32(b,0x20000388)} 3cc=${u32(b,0x200003cc)} 3f4=[${u32(b,0x200003f4)},${u32(b,0x200003f8)},${u32(b,0x200003fc)},${u32(b,0x20000400)}] be4=${str(b,0x20000be4,0x14)} bf8=${str(b,0x20000bf8,0x14)} 404=${u32(b,0x20000404)} pos=${u32(b,0x20000418)} c=[${u32(b,0x20000c00)},${u32(b,0x20000c04)},${u32(b,0x20000c08)}] 47c=${u32(b,0x2000047c)} len=${u8(b,0x20000d8c+0xfa)} t0=${str(b,0x20000d8c,12)} 1420=${str(b,0x20001420,0x48)}`;
console.log('== TRACK WRITE selection/playback probe');
{
  const b=mk(0xc00); const ee0=Buffer.from(b.eeprom);
  const p=(t)=>{const d=[];for(let i=0;i<65536;i++) if(b.eeprom[i]!==ee0[i]) d.push(i.toString(16)+':'+b.eeprom[i].toString(16));console.log(t,'\n ',st(b),'\n  ee',d.slice(0,12).join(','));};
  p('start');
  tap(b,6,60,60); p('tap D stopped');
  hold(b,1,250,100); p('START');
  // wait a little
  pump(b,300); p('after 300 playing');
  tap(b,6,60,60); p('tap D playing');
  tap(b,8,60,60); p('tap E playing');
  tap(b,19,60,60); p('tap ACCENT A');
  tap(b,21,60,60); p('tap SLIDE B');
  tap(b,9,60,60); p('tap F playing');
  hold(b,23,220,100); p('WN hold append');
  // now test FUNCTION+white select track pos 2, FUNCTION+DEL/INS
  b.setKey(3,1); pump(b,40); tap(b,8,60,40); b.setKey(3,0); pump(b,60); p('FUNCTION+key8(E)');
  b.setKey(3,1); pump(b,40); tap(b,5,60,40); b.setKey(3,0); pump(b,60); p('FUNCTION+key5 DEL');
  b.setKey(3,1); pump(b,40); tap(b,11,60,40); b.setKey(3,0); pump(b,60); p('FUNCTION+key11(G)');
  b.setKey(3,1); pump(b,40); tap(b,7,60,40); b.setKey(3,0); pump(b,60); p('FUNCTION+key7 INS');
  b.setKey(3,1); pump(b,40); tap(b,10,60,40); b.setKey(3,0); pump(b,60); p('FUNCTION+key10 CH');
  p('before stop');
  hold(b,1,250,100); p('STOP');
}
