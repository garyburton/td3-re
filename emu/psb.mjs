import fs from 'fs';
const st = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const ram = Buffer.from(st.ram, 'base64');
const a = parseInt(process.argv[2], 16); const n = parseInt(process.argv[3]);
const off = a - 0x20000000;
console.log(ram.subarray(off, off + n).toString('hex').match(/../g).join(' '));
