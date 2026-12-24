// 08007534 FUN_08007534

void FUN_08007534(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  FUN_08002e86();
  FUN_080034d8(500);
  iVar3 = DAT_0800759c;
  iVar4 = 0x1e;
  iVar2 = 0;
  do {
    FUN_08006008(*(undefined4 *)(iVar3 + iVar2 * 4));
    FUN_080034d8(iVar4);
    iVar2 = iVar2 + 1;
    iVar4 = iVar4 + 1;
  } while (iVar2 < 0x18);
  FUN_08002e70();
  FUN_080034d8(400);
  iVar2 = 0x50;
  iVar3 = 0x17;
  iVar4 = DAT_0800759c + -0x60;
  do {
    FUN_08006008(*(undefined4 *)(iVar4 + iVar3 * 4));
    FUN_080034d8(iVar2);
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + -3;
  } while (-1 < iVar3);
  FUN_08002e86();
  FUN_080034d8(1000);
  if (*DAT_080074e8 == '\0') {
    if (*DAT_080074ec == '\0') {
      uVar1 = 2;
      goto LAB_080074e2;
    }
  }
  else if (*DAT_080074ec != '\0') {
    uVar1 = 1;
    goto LAB_080074e2;
  }
  uVar1 = 0;
LAB_080074e2:
  FUN_080074f0(uVar1);
  return;
}


