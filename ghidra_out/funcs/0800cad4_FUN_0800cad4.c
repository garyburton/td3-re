// 0800cad4 FUN_0800cad4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cad4(int param_1)

{
  uint *puVar1;
  
  FUN_0800c2a4();
  *(undefined1 *)(param_1 + 0xd) = 1;
  _DAT_50000008 = _DAT_50000008 & 0xfffffffe;
  FUN_0800c244(param_1);
  FUN_0800c46c(param_1,0);
  puVar1 = DAT_0800cb30;
  *DAT_0800cb30 = *DAT_0800cb30 | 2;
  if (*(code **)(param_1 + 0x11c) != (code *)0x0) {
    (**(code **)(param_1 + 0x11c))(3);
  }
  FUN_0800c2c8(param_1);
  *puVar1 = *puVar1 & 0xfffffffd;
  if (*(code **)(param_1 + 0x11c) != (code *)0x0) {
    (**(code **)(param_1 + 0x11c))(3);
  }
  _DAT_50000008 = _DAT_50000008 | 1;
  return;
}


