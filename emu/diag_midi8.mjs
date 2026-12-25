import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT=84000;
function fresh(mode=0x200,warm=180){
 const b=new TD3Board(uc); b.init(image,{log:()=>{}}); b.loadState(JSON.parse(JSON.stringify(snap)));
 b.adcChannels[0]=1527;b.adcChannels[1]=0x400;b.adcChannels[2]=mode;
 const run=(n)=>{for(let i=0;i<n;i++)b.runCycles(UNIT); if(b.lastError) console.log('ERR',b.lastError);};
 for(let i=0;i<warm;i++)b.runCycles(UNIT);
 return {b,run};
}
const st=b=>`cv=${(b.timers[0x40000000].chcv[0]>>>0).toString(16)} g=${((b.gpio[1].octl>>>5)&1)} a=${((b.gpio[1].octl>>>3)&1)===0?1:0} led=${b.ledWord.toString(16)}`;
const key=(b,run,k,h=100,g=80)=>{b.setKey(k,1);run(h);b.setKey(k,0);run(g);};
// Pattern write pitch mode with proper warm
{
 const {b,run}=fresh(0x200,180);
 key(b,run,2); console.log('after PITCH key',st(b),'ui364',b.e.mem_read(0x20000364,1)[0]);
 const pat0=Buffer.from(b.e.mem_read(0x20000d54,0x38));
 b.midiRx([0x90,0x3c,0x64]); run(30); console.log('midi note in pitch',st(b));
 const pat1=Buffer.from(b.e.mem_read(0x20000d54,0x38)); console.log('pattern diff',pat0.equals(pat1),Buffer.from(pat0).toString('hex'),Buffer.from(pat1).toString('hex'));
 b.midiRx([0x80,0x3c,0]); run(20); console.log('note off',st(b),'led',b.ledWord.toString(16));
 // key4 press
 key(b,run,4,80,40); console.log('after key4',st(b));
}
// Pattern write normal
{
 const {b,run}=fresh(0x200,180);
 const pat0=Buffer.from(b.e.mem_read(0x20000d54,0x38));
 b.midiRx([0x90,0x3c,0x64]); run(30); console.log('normal MIDI note',st(b));
 const pat1=Buffer.from(b.e.mem_read(0x20000d54,0x38)); console.log('normal pat diff',pat0.equals(pat1));
}
// velocity threshold 90..100
for(const v of [95,96,97,98]){
 const {b,run}=fresh(0x200,180);
 b.midiRx([0x90,0x3c,v]); run(25); console.log('vel',v,st(b));
}
