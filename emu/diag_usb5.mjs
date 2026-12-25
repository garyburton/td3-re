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
const run=(n)=>{for(let i=0;i<n;i++){if(!b.runCycles(UNIT)){console.log('ERR',b.lastError);break;}}};
for(let i=0;i<150;i++)b.runCycles(UNIT);
b.usbAttach();
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
function packetizeSysex(raw){
 const out=[]; for(let i=0;i<raw.length;i+=3){ const c=raw.slice(i,i+3), last=i+3>=raw.length; const cin=last?4+c.length:4; out.push(cin,...c); while(c.length<3)c.push(0);} return out;
}
function packetizeRaw(raw){ // note/cc etc
 const out=[]; const hi=raw[0]&0xf0; let cin=0; if(hi===0x80)cin=8; else if(hi===0x90)cin=9; else if(hi===0xb0)cin=0xb; else if(hi===0xe0)cin=0xe; else if(hi===0xc0||hi===0xd0)cin=0xc; else cin=0xf;
 out.push(cin,...raw); while(out.length%4)out.push(0); return out;
}
const usbOut=[];
const origW=b.usbWrite.bind(b);
b.usbWrite=(wa,v)=>{ const n0=b.usbTx.length; const r=origW(wa,v); if(b.usbTx.length>n0) usbOut.push(...b.usbTx.slice(n0)); return r; };
function decodePackets(bytes){
 const raw=[]; for(let i=0;i+3<bytes.length;i+=4){ const cin=bytes[i]&0xf; const len=cin===5||cin===0xf?1:cin===6||cin===2||cin===0xc||cin===0xd?2:cin===4||cin===7||cin===8||cin===9||cin===0xa||cin===0xb||cin===0xe?3:0; for(let j=1;j<=len;j++) raw.push(bytes[i+j]); }
 return raw;
}
// USB note
b.midiTx.length=0;b.usbTx.length=0;usbOut.length=0;
b.usbMidiRx(packetizeRaw([0x90,0x3c,0x64])); run(30);
console.log('USB note: cv',(b.timers[0x40000000].chcv[0]>>>0).toString(16),'gate',((b.gpio[1].octl>>>5)&1),'midiTx',hex(b.midiTx),'usbTx',hex(b.usbTx));
b.midiTx.length=0;b.usbTx.length=0;usbOut.length=0;
b.usbMidiRx(packetizeRaw([0x80,0x3c,0])); run(30);
console.log('USB noteoff: gate',((b.gpio[1].octl>>>5)&1),'midiTx',hex(b.midiTx),'usbTx',hex(b.usbTx));
// 0x75 after channel change via USB 0x0e (0E 00 out=11 in=16)
let raw=[]; b.usbTx.length=0;usbOut.length=0;b.midiTx.length=0;
b.usbMidiRx(packetizeSysex([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x0e,0x00,0x0b,0x10,0xf7])); run(40);
console.log('USB 0E: ee3081/2',Buffer.from(b.eeprom.slice(0x3081,0x3083)).toString('hex'),'usbTx',hex(b.usbTx),'midiTx',hex(b.midiTx));
b.usbTx.length=0;usbOut.length=0;b.midiTx.length=0;
b.usbMidiRx(packetizeSysex([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x75,0xf7])); run(60);
console.log('USB 75: usbTx',hex(b.usbTx),'midiTx',hex(b.midiTx));
if(b.usbTx.length){const bytes=[];for(const x of b.usbTx) bytes.push(parseInt(x,16)); console.log(' decoded raw',hex(decodePackets(bytes)));}
// 0x77 read pattern section0 pattern0
b.usbTx.length=0;usbOut.length=0;b.midiTx.length=0;
b.usbMidiRx(packetizeSysex([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x77,0x00,0x00,0xf7])); run(80);
console.log('USB 77: usbTx len',b.usbTx.length,'preview',hex(b.usbTx.slice(0,80)),'midiTx',hex(b.midiTx));
if(b.usbTx.length){const bytes=[];for(const x of b.usbTx) bytes.push(parseInt(x,16)); const dec=decodePackets(bytes); console.log(' decoded len',dec.length, hex(dec.slice(0,40)),'...',hex(dec.slice(-4)));}
// 0x78 write test: read current pattern bytes from EEPROM block0 and write via USB
const pat=Array.from(b.eeprom.slice(0,0x38));
const nib=[]; for(const v of pat){nib.push((v>>4)&0xf, v&0xf);}
b.usbTx.length=0;usbOut.length=0;b.midiTx.length=0;
const req=[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x78,0x00,0x00,...nib,0xf7];
console.log('78 req len',req.length,'pkts',packetizeSysex(req).length);
b.usbMidiRx(packetizeSysex(req)); run(120);
console.log('USB 78: usbTx',hex(b.usbTx),'midiTx',hex(b.midiTx),'ee0',Buffer.from(b.eeprom.slice(0,8)).toString('hex'));
