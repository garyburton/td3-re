// 08007ca4 FUN_08007ca4

void FUN_08007ca4(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_08007cd4;
  iVar2 = FUN_08004360(*(undefined4 *)(DAT_08007cd4 + 8));
  if ((iVar2 != 1) && (*(int *)(iVar1 + 0x28) == 0)) {
    *DAT_08007cd8 = 0x20;
    if (*DAT_08007cdc != 0) {
      FUN_08007d90(*DAT_08007ce0);
    }
  }
  FUN_08006170();
  return;
}


