// 08006570 FUN_08006570

void FUN_08006570(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080068d4();
  if (iVar1 == 0) {
    return;
  }
  uVar2 = FUN_08003f9c();
  *(char *)(DAT_08006590 + 2) = (char)uVar2;
  FUN_08006594(uVar2,param_2);
  return;
}


