// 08008884 FUN_08008884

void FUN_08008884(void)

{
  int iVar1;
  
  iVar1 = DAT_080088bc;
  if (*(uint *)(DAT_080088bc + 0x14) < 4) {
    *(uint *)(DAT_080088bc + 0x14) = *(uint *)(DAT_080088bc + 0x14) + 1;
  }
  else {
    *(undefined4 *)(DAT_080088bc + 4) = 1;
    *(undefined4 *)(iVar1 + 0x14) = 0;
  }
  if (*(uint *)(iVar1 + 0x18) < 9) {
    *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) + 1;
  }
  else {
    *(undefined4 *)(iVar1 + 8) = 1;
    *(undefined4 *)(iVar1 + 0x18) = 0;
  }
  if (*(uint *)(iVar1 + 0x1c) < 0x13) {
    *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) + 1;
    return;
  }
  *(undefined4 *)(iVar1 + 0xc) = 1;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  return;
}


