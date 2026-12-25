// 0800cce0 FUN_0800cce0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cce0(int param_1)

{
  uint *puVar1;
  uint uVar2;
  
  *DAT_0800cde0 = *DAT_0800cde0 & 0xfffffffe;
  FUN_0800c4d4(param_1,0);
  for (uVar2 = 0; puVar1 = DAT_0800cde0, uVar2 < *(byte *)(param_1 + 4); uVar2 = uVar2 + 1 & 0xff) {
    *(undefined4 *)(uVar2 * 0x20 + 0x50000908) = 0xff;
    *(undefined4 *)(uVar2 * 0x20 + 0x50000b08) = 0xff;
  }
  DAT_0800cde0[5] = 0xffffffff;
  puVar1 = puVar1 + 6;
  *puVar1 = *puVar1 & 0xffc0ffff;
  *puVar1 = *puVar1 & 0xfffffff0;
  *puVar1 = 0x10001;
  puVar1 = DAT_0800cde0;
  DAT_0800cde0[4] = 0xb;
  puVar1[3] = 0xb;
  puVar1 = DAT_0800cde0 + -1;
  *puVar1 = *puVar1 & 0xfffff80f;
  *puVar1 = *puVar1;
  FUN_0800c414(param_1);
  _DAT_50000014 = 0x1000;
  puVar1 = DAT_0800cde0 + 0x3f;
  *puVar1 = *puVar1 & 0xfffffffc;
  *puVar1 = *puVar1 & 0xfff3ffff;
  *puVar1 = *puVar1 & 0xfc3fffff;
  if (-1 < (int)(*puVar1 << 0x10)) {
    *puVar1 = *puVar1 | 0x40;
    *puVar1 = *puVar1;
    *puVar1 = *puVar1 | 0x8000;
  }
  puVar1 = DAT_0800cde4;
  *(undefined4 *)(param_1 + 0x40) = 0x40;
  *(undefined1 *)(param_1 + 0x3c) = 0;
  *puVar1 = *puVar1 & 0xfffffffc;
  *puVar1 = *puVar1 & 0xfff3ffff;
  if (-1 < (int)(*puVar1 << 0x10)) {
    *puVar1 = *puVar1 | 0x40;
    *puVar1 = *puVar1;
    *puVar1 = *puVar1 | 0x8000;
  }
  *(undefined4 *)(param_1 + 0xa0) = 0x40;
  *(undefined1 *)(param_1 + 0x9c) = 0;
  *(undefined1 *)(param_1 + 0xd) = 1;
  return;
}


