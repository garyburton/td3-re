// 08003e00 FUN_08003e00

undefined4 FUN_08003e00(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_08003e20;
  if (param_1 < 0x33) {
    return 1;
  }
  *(undefined1 *)(DAT_08003e20 + 1) = 0;
  FUN_08004344(*(undefined4 *)(iVar1 + 0x24),0x3f,1);
  return 0;
}


