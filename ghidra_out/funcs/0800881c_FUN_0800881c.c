// 0800881c FUN_0800881c

void FUN_0800881c(void)

{
  int iVar1;
  
  if (*(int *)(DAT_08008844 + 0xc) == 0) {
    return;
  }
  *(undefined4 *)(DAT_08008844 + 0xc) = 0;
  FUN_08003688();
  FUN_08009780();
  FUN_08003cec();
  FUN_080074b0();
  iVar1 = DAT_08008880;
  if (*(uint *)(DAT_08008880 + 0x20) < 0x18) {
    *(uint *)(DAT_08008880 + 0x20) = *(uint *)(DAT_08008880 + 0x20) + 1;
    return;
  }
  *(undefined4 *)(DAT_08008880 + 0x20) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 1;
  return;
}


