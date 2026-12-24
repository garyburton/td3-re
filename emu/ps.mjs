import fs from 'fs';
const st = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const ram = Buffer.from(st.ram, 'base64');
const a = parseInt(process.argv[2], 16); // absolute 0x2000xxxx
const n = parseInt(process.argv[3]);
const off = a - 0x20000000;
const out = [];
for (let i = 0; i < n; i++) out.push(ram.readUInt16LE(off + i * 2));
console.log(a.toString(16), out.join(' '));
