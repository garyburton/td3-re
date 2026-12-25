// 0800cb34 FUN_0800cb34

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800cb34(int param_1)

{
  uint uVar1;
  uint *puVar2;
  
  uVar1 = (*DAT_0800cba8 & 7) >> 1;
  DAT_0800cba8[0x3e] = DAT_0800cba8[0x3e] | (uint)*(byte *)(DAT_0800cbac + uVar1);
  puVar2 = DAT_0800cba8 + -1;
  *puVar2 = *puVar2 & 0xfffffeff;
  *puVar2 = *puVar2 | 0x100;
  if (*(char *)(DAT_0800cbb0 + uVar1) == '\x03') {
    *(undefined1 *)(param_1 + 1) = 0;
    *(undefined2 *)(param_1 + 8) = 0x200;
    _DAT_5000000c = _DAT_5000000c & 0xffffc3ff | 0x2400;
  }
  else {
    *(undefined1 *)(param_1 + 1) = 1;
    *(undefined2 *)(param_1 + 8) = 0x40;
    _DAT_5000000c = _DAT_5000000c & 0xffffc3ff | 0x1400;
  }
  _DAT_50000014 = 0x2000;
  return 1;
}


