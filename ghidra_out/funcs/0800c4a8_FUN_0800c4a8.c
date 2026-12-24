// 0800c4a8 FUN_0800c4a8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c4a8(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  _DAT_50000010 = 0x10;
  do {
    uVar1 = uVar1 + 1;
  } while (uVar1 <= DAT_0800c4d0);
  if (*(code **)(param_1 + 0x118) != (code *)0x0) {
    (**(code **)(param_1 + 0x118))(3);
  }
  return 0;
}


