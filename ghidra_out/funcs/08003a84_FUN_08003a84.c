// 08003a84 FUN_08003a84

void FUN_08003a84(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = FUN_08004c90(*(undefined4 *)(DAT_08003adc + 4),*DAT_08003ae0,
                       *(undefined4 *)(DAT_08003ad8 + 4));
  if (iVar1 == 0) {
    iVar2 = FUN_08006f60();
    FUN_08003b06(iVar2,param_1,0x38);
    FUN_08003ae8(iVar2,DAT_08003ae4,0x38);
    iVar1 = DAT_08003ae4;
    uVar3 = 0;
    do {
      if (*(char *)(iVar1 + uVar3) != *(char *)(param_1 + uVar3)) {
        FUN_08003b06(iVar2 + uVar3,param_1 + uVar3,1);
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x38);
  }
  return;
}


