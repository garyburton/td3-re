// 08008294 FUN_08008294

void FUN_08008294(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_080082c0;
  iVar1 = DAT_080082bc;
  if (*(char *)(DAT_080082b8 + 0x31) == '\0') {
    *(undefined4 *)(DAT_080082bc + 0x50) = 2;
    *(undefined4 *)(iVar1 + 0x24) = 3;
    *(undefined4 *)(iVar2 + 0x1c) = 3;
    return;
  }
  *(undefined4 *)(DAT_080082bc + 0x24) = 2;
  *(undefined4 *)(iVar1 + 0x50) = 3;
  *(undefined4 *)(iVar2 + 0x1c) = 4;
  return;
}


