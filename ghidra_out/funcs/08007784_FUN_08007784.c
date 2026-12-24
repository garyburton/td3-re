// 08007784 FUN_08007784

void FUN_08007784(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0800779c;
  if (*(int *)(DAT_0800779c + 0x14) != 0) {
    iVar2 = *(int *)(DAT_0800779c + 0x14) + -1;
    *(int *)(DAT_0800779c + 0x14) = iVar2;
    if (iVar2 == 0) {
      *(undefined4 *)(iVar1 + 0x10) = 0;
      FUN_08009a70(0x3f);
      return;
    }
  }
  return;
}


