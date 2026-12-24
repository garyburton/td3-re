// 080083dc FUN_080083dc

void FUN_080083dc(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_08008420;
  if ((*(int *)(DAT_08008420 + 0x40) == 0) ||
     (iVar2 = *(int *)(DAT_08008420 + 0x40) + -1, *(int *)(DAT_08008420 + 0x40) = iVar2, iVar2 != 0)
     ) {
    return;
  }
  iVar2 = *(int *)(iVar1 + 0x10);
  if (iVar2 == 1) {
    FUN_08007ca4();
  }
  else {
    if (iVar2 == 2) {
      FUN_08007ce4();
    }
    else {
      if (iVar2 != 3) goto LAB_0800840e;
      FUN_08007ca4();
    }
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar1 + 0x3c);
  }
LAB_0800840e:
  *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + -1;
  FUN_08007d40();
  return;
}


