// 0800c1c4 FUN_0800c1c4

void FUN_0800c1c4(int param_1)

{
  uint *puVar1;
  uint uVar2;
  
  if (param_1 + DAT_0800c1f0 == 0) {
    uVar2 = 0x411;
  }
  else {
    if (param_1 + DAT_0800c1f0 != 0xf400) {
      return;
    }
    uVar2 = 0x30e;
  }
  FUN_0800b9ec(uVar2);
  puVar1 = (uint *)(DAT_0800b9e8 + (uVar2 >> 6));
  *puVar1 = *puVar1 & ~(1 << (uVar2 & 0x1f));
  return;
}


