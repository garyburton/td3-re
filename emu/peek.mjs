import fs from 'fs';
const img = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const BASE = 0x08002800;
for (const s of process.argv.slice(2)) {
  const a = parseInt(s, 16);
  console.log(s, '=', img.readUInt32LE(a - BASE).toString(16));
}
