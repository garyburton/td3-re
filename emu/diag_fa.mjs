import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const funcs = fs.readFileSync('/workspace/td3-re/ghidra_out/functions.tsv', 'utf8').trim().split('\n').map(l => { const [a, n] = l.split('\t'); return { a: parseInt(a, 16), n }; }).sort((x, y) => x.a - y.a);
const fnOf = (pc) => { let r = '?'; for (const f of funcs) { if (f.a <= pc) r = f.n; else break; } return r; };
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0] = Math.round(61 * 0x7d2 / 0x50); b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x600;
const UNIT = 84000; let done = false;
b.e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a, s, v) => {
  if ((Number(a) >>> 0) === 0x40013828 && (Number(v) & 0xff) === 0xfa && !done) {
    done = true;
    const sp = b.e.reg_read_i32(uc.ARM_REG_SP) >>> 0;
    const lr = (b.e.reg_read_i32(uc.ARM_REG_LR) >>> 0);
    console.log('SP', sp.toString(16), 'LR', lr.toString(16));
    const words = b.e.mem_read(sp, 0x200);
    for (let i = 0; i < 0x200; i += 4) {
      const w = words[i] | words[i + 1] << 8 | words[i + 2] << 16 | words[i + 3] << 24;
      const wu = w >>> 0;
      if (wu >= 0x08002800 && wu < 0x08020000) console.log('stack+' + i.toString(16), wu.toString(16), fnOf(wu & ~1));
    }
  }
}, null, 0x40013828, 0x4001382b);
const pump = (n) => { for (let i = 0; i < n; i++) if (!b.runCycles(UNIT)) return false; return true; };
pump(150);
b.setKey(1, 1);
pump(200);
