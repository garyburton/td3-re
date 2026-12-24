// 08008ce0 thunk_FUN_0800bec4

void thunk_FUN_0800bec4(void)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = DAT_0800bef4;
  iVar2 = FUN_0800bf18(DAT_0800bef4,1);
  if (iVar2 != 0) {
    FUN_0800bf10(uVar1,1);
    if (*DAT_0800bef8 == 0) {
      FUN_0800befc(uVar1);
      return;
    }
    *DAT_0800bef8 = *DAT_0800bef8 + -1;
  }
  return;
}


