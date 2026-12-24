// 08005bc8 FUN_08005bc8

void FUN_08005bc8(uint param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)(DAT_08005bfc + param_1 * 8);
  pbVar1[4] = 0;
  pbVar1[5] = 0;
  pbVar1[6] = 0;
  pbVar1[7] = 0;
  if (*pbVar1 < 3) {
    *pbVar1 = 0;
    return;
  }
  *pbVar1 = 1;
  if (*(int *)(DAT_08005c00 + 0x28) != 0) {
    FUN_0800aa18(4,param_1 & 0xff,0);
    *DAT_08005c04 = 0x20;
  }
  return;
}


