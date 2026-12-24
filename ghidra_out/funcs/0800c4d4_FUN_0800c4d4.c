// 0800c4d4 FUN_0800c4d4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c4d4(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  _DAT_50000010 = param_2 << 6 | 0x20;
  do {
    uVar1 = uVar1 + 1;
  } while (uVar1 <= DAT_0800c508);
  if (*(code **)(param_1 + 0x118) != (code *)0x0) {
    (**(code **)(param_1 + 0x118))(3);
  }
  return 0;
}


