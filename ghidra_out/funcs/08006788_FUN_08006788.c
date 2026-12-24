// 08006788 FUN_08006788

void FUN_08006788(void)

{
  int iVar1;
  
  iVar1 = DAT_080067b4;
  if (*DAT_080067b0 == '\0') {
    if (*(int *)(DAT_080067b4 + 0x10) == 0) {
      *DAT_080067b8 = 0;
      *(undefined4 *)(iVar1 + 0x14) = 0;
      *(undefined4 *)(iVar1 + 8) = 0;
      iVar1 = DAT_080067bc;
      *(undefined4 *)(DAT_080067bc + 8) = 0;
      *(undefined4 *)(iVar1 + 0xc) = 0;
      *(undefined1 *)(iVar1 + 0x48) = 1;
    }
  }
  return;
}


