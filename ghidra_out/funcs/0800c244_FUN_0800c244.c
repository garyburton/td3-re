// 0800c244 FUN_0800c244

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c244(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  _DAT_50000010 = _DAT_50000010 | 1;
  do {
    uVar1 = uVar1 + 1;
  } while (uVar1 <= DAT_0800c2a0);
  if (*(code **)(param_1 + 0x118) != (code *)0x0) {
    (**(code **)(param_1 + 0x118))(3);
  }
  _DAT_50000008 = _DAT_50000008 & 0xffffff7f;
  uVar1 = _DAT_50000038 | 0x2d0000;
  if (*(char *)(param_1 + 5) != '\0') {
    uVar1 = _DAT_50000038 | 0x3d0000;
  }
  _DAT_50000038 = uVar1;
  if (*(code **)(param_1 + 0x11c) != (code *)0x0) {
    (**(code **)(param_1 + 0x11c))(0x14);
  }
  return 0;
}


