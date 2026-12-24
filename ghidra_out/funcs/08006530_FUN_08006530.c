// 08006530 FUN_08006530

void FUN_08006530(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_080068d4();
  if (iVar1 != 0) {
    uVar2 = FUN_08003570();
    if (uVar2 == 0) {
      FUN_080041a8();
      return;
    }
    if ((uVar2 != *(byte *)(DAT_08006568 + 2)) &&
       (*(char *)(DAT_08006568 + 2) = (char)uVar2, *DAT_0800656c != '\x01')) {
      FUN_08006594(uVar2,param_2);
      return;
    }
  }
  return;
}


