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
function req(b,run,raw,wait=100){b.usbTx.length=0;b.midiTx.length=0;b.usbMidiRx(packetizeSysex(raw));run(wait);return decode(b.usbTx.map(x=>parseInt(x,16)));}
for(const [sec,pat] of [[0,0],[0,1],[1,0],[0,8],[3,15]]){
 const {b,run}=fresh();
 const raw=req(b,run,[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x77,sec,pat,0xf7],150);
 console.log('77 sec',sec,'pat',pat,'txlen',b.usbTx.length,'rawlen',raw.length,'head',hex(raw.slice(0,14)),'tail',hex(raw.slice(-4)),'midiTx',hex(b.midiTx));
}
// 78 write changed pattern and reply
{
 const {b,run}=fresh(); const pat=Array.from(b.eeprom.slice(0,0x38)); pat[1]=0x2b;
 const nib=[]; for(const v of pat) nib.push((v>>4)&0xf, v&0xf);
 const raw=req(b,run,[0xf0,0x00,0x20,0x32,0x00,0x01,0x0a,0x78,0x00,0x00,...nib,0xf7],160);
 console.log('78 write long txlen',b.usbTx.length,'raw',hex(raw),'ee',Buffer.from(b.eeprom.slice(0,4)).toString('hex'));
 // async unasked settings? maybe also check after wait more
 b.usbTx.length=0; run(100); console.log('after wait usbTx',hex(b.usbTx));
}
