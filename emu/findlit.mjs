import fs from 'fs';
const img = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const BASE = 0x08002800;
const rows = fs.readFileSync('/workspace/td3-re/ghidra_out/functions.tsv', 'utf8').trim().split('\n').map(l => l.split('\t')).filter(r => r[0].startsWith('08')).map(r => ({ a: parseInt(r[0], 16), n: r[1], sz: parseInt(r[2]) })).sort((x, y) => x.a - y.a);
function funcOf(a) { let f = null; for (const r of rows) if (r.a <= a) f = r; return f; }
for (const target of process.argv.slice(2)) {
  const val = parseInt(target, 16) >>> 0;
  const pat = Buffer.alloc(4); pat.writeUInt32LE(val);
  const hits = [];
  let i = 0;
  while (true) { const j = img.indexOf(pat, i); if (j < 0) break; const fa = BASE + j; const f = funcOf(fa); hits.push(fa.toString(16) + (f ? ' in ' + f.a.toString(16) + ' ' + f.n : '')); i = j + 1; }
  console.log(target, '->', hits.join(' | '));
}
