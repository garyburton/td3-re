// 080076fc FUN_080076fc

void FUN_080076fc(void)

{
  int iVar1;
  
  iVar1 = DAT_08007770;
  if (((*DAT_08007760 == '\0') && (*DAT_08007764 == '\x03')) && (*DAT_08007768 == 0)) {
    *(uint *)(DAT_08007770 + 4) = (uint)(*DAT_0800776c != 0);
    if (*DAT_08007774 == 0) {
      FUN_0800692c();
      FUN_080096ec();
      FUN_080093a8();
      FUN_0800695c();
      FUN_08003b88();
    }
    else {
      FUN_08006fac();
    }
    if (*(int *)(iVar1 + 4) == 0) {
      FUN_08003a84(DAT_08007780);
      return;
    }
    FUN_08003a84(DAT_08007778);
    *DAT_0800777c = 0xffff;
  }
  return;
}


