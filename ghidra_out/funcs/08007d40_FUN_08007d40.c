// 08007d40 FUN_08007d40

void FUN_08007d40(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08007d60;
  uVar2 = *(int *)(DAT_08007d60 + 0x20) + 1;
  *(uint *)(DAT_08007d60 + 0x20) = uVar2;
  if (*(uint *)(iVar1 + 0x24) < uVar2) {
    *(undefined4 *)(iVar1 + 0x20) = 0;
    *DAT_08007d64 = *DAT_08007d64 ^ 1;
  }
  return;
}


