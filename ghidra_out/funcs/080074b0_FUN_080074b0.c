// 080074b0 FUN_080074b0

void FUN_080074b0(void)

{
  int iVar1;
  
  if (*(int *)(DAT_080074c4 + 4) != 0) {
    iVar1 = *(int *)(DAT_080074c4 + 4) + -1;
    *(int *)(DAT_080074c4 + 4) = iVar1;
    if (iVar1 == 0) {
      FUN_08006644();
      return;
    }
  }
  return;
}


