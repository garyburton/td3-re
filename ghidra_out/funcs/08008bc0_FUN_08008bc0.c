// 08008bc0 FUN_08008bc0

void FUN_08008bc0(void)

{
  int iVar1;
  
  if ((*(uint *)(DAT_08008c1c + 0x10) & 1) != 0) {
    *(uint *)(DAT_08008c1c + 0x10) = *(uint *)(DAT_08008c1c + 0x10) & 0xfffffffe;
    iVar1 = DAT_08008c20;
    if (*(int *)(DAT_08008c20 + 0x10) != 0) {
      *(int *)(DAT_08008c20 + 0x54) = *(int *)(DAT_08008c20 + 0x54) + 1;
    }
    if (*(int *)(iVar1 + 8) == 1) {
      FUN_08008294();
    }
    if (*(uint *)(iVar1 + 0x50) <= *(uint *)(iVar1 + 0x4c)) {
      *(undefined4 *)(iVar1 + 0x4c) = 0;
      if (*DAT_08008c24 == 0) {
        if (*(char *)(DAT_08008c28 + 0x44) == '\0') {
          FUN_08007fe4();
        }
      }
      else {
        FUN_08009180();
      }
      FUN_08007d40();
      return;
    }
    *(uint *)(iVar1 + 0x4c) = *(uint *)(iVar1 + 0x4c) + 1;
  }
  return;
}


