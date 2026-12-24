// 08004014 FUN_08004014

void FUN_08004014(void)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  
  pcVar2 = DAT_080040a0;
  iVar1 = DAT_08004094;
  if (*DAT_0800408c != 0) {
    if (*DAT_08004090 == '\x03') {
      uVar3 = *(uint *)(DAT_08004094 + 4);
      *(uint *)(DAT_08004094 + 4) = uVar3 | 0x10;
      if (*pcVar2 == '\0') {
        if (*(char *)(DAT_080040a4 + 0x31) == '\0') {
          uVar3 = uVar3 & 0xfffffe7f | 0x10;
        }
        else {
          uVar3 = uVar3 | 400;
        }
        *(uint *)(iVar1 + 4) = uVar3;
        if (*DAT_080040a8 != 0) {
          *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xffffff6f | 0x200;
        }
      }
    }
    else if ((*DAT_08004090 != '\x02') && (*DAT_08004098 != 0)) {
      if (*(int *)(DAT_08004094 + 0x10) == 0) {
        if (*(int *)(DAT_08004094 + 0x14) == 0) {
          uVar3 = (uint)*DAT_080040ac;
        }
        else {
          uVar3 = (uint)*(byte *)(DAT_0800409c + 0xfb);
        }
      }
      else {
        uVar3 = (uint)*(byte *)(DAT_0800409c + 0xfa);
      }
      FUN_08006cc4(uVar3 + 1);
      return;
    }
  }
  return;
}


