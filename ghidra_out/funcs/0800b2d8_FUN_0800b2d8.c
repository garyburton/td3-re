// 0800b2d8 FUN_0800b2d8

undefined4 FUN_0800b2d8(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((*(uint *)(DAT_0800b2fc + 0xc) & 1) != 0) {
    return 1;
  }
  if (*(int *)(DAT_0800b2fc + 0xc) << 0x1b < 0) {
    uVar1 = 3;
  }
  else if (*(int *)(DAT_0800b2fc + 0xc) << 0x1d < 0) {
    return 2;
  }
  return uVar1;
}


