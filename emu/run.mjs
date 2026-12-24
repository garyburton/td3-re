// Boot the stock TD-3 firmware on the peripheral model (no firmware patches).
import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const board = new TD3Board(uc);

const totalMs = Number(process.argv[2] || 9000);
const origW = board.i2cHandleRxByte.bind(board);
let i2cWrites = 0, i2cReads = 0;
board.i2cHandleRxByte = (byte) => {
  if (board.i2c.kind === 'data') i2cWrites++;
  return origW(byte);
};
board.init(image, { log: (m) => console.log('LOG', m), debug: false });
console.log('SP', board.u32(0x08002800).toString(16), 'reset', board.u32(0x08002804).toString(16));

let sawSystick = false, sawSettings = false, sawMainLoop = false;
const t0 = Date.now();
for (let i = 0; i < totalMs; i++) {
  const ok = board.runCycles(84000);
  const pc = board.pc();
  if (!sawSystick && board.systick.ctlr === 7) { sawSystick = true; console.log('>> SysTick configured at', i + 1, 'units, rvr', board.systick.rvr); }
  if (!sawSettings && board.eeprom[0x3080] === 0xa5) { sawSettings = true; console.log('>> settings block written at', i + 1, 'units'); }
  if (!sawMainLoop && (pc >= 0x800b54b && pc < 0x800b570)) { sawMainLoop = true; console.log('>> in main superloop at', i + 1, 'units, pc', pc.toString(16)); }
  if (!ok || board.lastError) { console.log('STOP at', i, 'pc', pc.toString(16), 'err', board.lastError); break; }
  if ((i + 1) % 500 === 0) console.log('t=' + (i + 1), 'pc=' + pc.toString(16), 'sys=' + board.systick.ctlr.toString(16) + '/' + board.systick.rvr, 'i2cW=' + i2cWrites, 'insn=' + board.insnTotal, 'wall=' + ((Date.now() - t0) / 1000).toFixed(1) + 's', 'err=' + (board.lastError || '-'));
}
console.log('final pc', board.pc().toString(16), 'insn', board.insnTotal, 'err', board.lastError);
console.log('i2c writes', i2cWrites, 'settings', Buffer.from(board.eeprom.subarray(0x3080, 0x308c)).toString('hex'));
console.log('timers:', Object.entries(board.timers).map(([b, t]) => Number(b).toString(16) + ' ctl=' + t.ctl0.toString(16) + ' psc=' + t.psc + ' car=' + t.car).join(' | '));
