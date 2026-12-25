import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
const hex=a=>a.map(x=>x.toString(16).padStart(2,'0')).join(' ');
function fresh(){
 const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
 b.adcChannels[0]=1527;b.adcChannels[1]=0xe00;b.adcChannels[2]=0x600;
 for(let i=0;i<150;i++)b.runCycles(UNIT);
 b.usbAttach(); b.usbTx.length=0; b.midiTx.length=0;
 const run=(n)=>{for(let i=0;i<n;i++){if(!b.runCycles(UNIT)){console.log('ERR',b.lastError);break;}}};
 return {b,run};
}
function packetizeSysex(raw){const out=[];for(let i=0;i<raw.length;i+=3){const c=raw.slice(i,i+3),last=i+3>=raw.length;const cin=last?4+c.length:4;out.push(cin,c[0]||0,c[1]||0,c[2]||0);}return out;}
function decode(bytes){const raw=[];for(let i=0;i+3<bytes.length;i+=4){const cin=bytes[i]&0xf;const len=[0,0,2,3,3,1,2,3,3,3,3,3,2,2,3,1][cin]||0;for(let j=1;j<=len;j++)raw.push(bytes[i+j]);}return raw;}
for(const [name,payload] of [['1B01',[0x1b,0x01]],['1A03',[0x1a,0x03]],['75',[0x75]],['0E',[0x0e,0,0x0b,0x10]]]){
 const {b,run}=fresh();
 b.usbMidiRx(packetizeSysex([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,...payload,0xf7])); run(80);
 const bytes=b.usbTx.map(x=>parseInt(x,16));
 console.log(name,'usbTx',hex(bytes),'raw',hex(decode(bytes)),'midiTx',hex(b.midiTx),'ee',Buffer.from(b.eeprom.slice(0x3080,0x308c)).toString('hex'));
}
// 0x77 working pattern change?
{
 const {b,run}=fresh();
 const before=Buffer.from(b.e.mem_read(0x20000d54,0x38)).toString('hex');
 b.usbMidiRx(packetizeSyshex ? [] : packetizeSysex([0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x77,0x00,0x01,0xf7])); run(120);
 const after=Buffer.from(b.e.mem_read(0x20000d54,0x38)).toString('hex');
 console.log('77 pat1 working changed?',before!==after,'before',before.slice(0,16),'after',after.slice(0,16));
}
