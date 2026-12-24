// Boot the stock TD-3 firmware on the peripheral model (no firmware patches).
import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const board = new TD3Board(uc);
const milestones = { mainLoop: false, eepromWrites: 0, settings: false };
const origW = board.i2cHandleRxByte.bind(board);
let lastMemAddr = -1;
board.i2cHandleRxByte = (byte) => {
  const c = board.i2c;
  if (c.kind === 'data') { milestones.eepromWrites++; if (c.memAddr === 0x3080) lastMemAddr = byte; }
  return origW(byte);
};
board.init(image, { log: (m) => console.log('LOG', m), debug: false });
console.log('SP', board.u32(0x08002800).toString(16), 'reset', board.u32(0x08002804).toString(16));

const ms = Number(process.argv[2] || 300);
for (let i = 0; i < ms; i++) {
  const ok = board.runCycles(84000); // 1 ms
  const pc = board.pc();
  if (!milestones.mainLoop && pc >= 0x08004800 && pc < 0x08004c00) { milestones.mainLoop = true; console.log('>> main loop at', i, 'ms, pc', pc.toString(16)); }
  if (!board._seen640 && board.eeprom[0x3080] === 0xa5) { board._seen640 = true; console.log('>> EEPROM settings block written at', i, 'ms (0x3080=0xA5)'); }
  if (i % 25 === 24) console.log('t=' + (i + 1) + 'ms pc=' + pc.toString(16), 'pending=' + JSON.stringify(board.pending), 'err=' + (board.lastError || '-'), 'eew=' + milestones.eepromWrites, 'sysTick=' + board.systick.ctlr.toString(16));
  if (!ok) { console.log('STOP at ms', i, 'err', board.lastError, 'pc', pc.toString(16)); break; }
}
console.log('final pc', board.pc().toString(16), 'insn', board.insnTotal, 'err', board.lastError);
console.log('eeprom writes', milestones.eepromWrites, 'settings byte', board.eeprom[0x3080].toString(16));
console.log('timer state:', Object.entries(board.timers).map(([b, t]) => b.toString(16) + ' ctl=' + t.ctl0.toString(16) + ' psc=' + t.psc + ' car=' + t.car + ' intf=' + t.intf.toString(16)).join(' | '));
console.log('eeprom sample 0x3080:', Buffer.from(board.eeprom.subarray(0x3080, 0x308c)).toString('hex'));
function d(n){return n<0x1000?('0'+(n&0xfff).toString(16)).slice(-3):('0'+n.toString(16)).slice(-4)}
