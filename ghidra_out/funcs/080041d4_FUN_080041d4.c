// 080041d4 FUN_080041d4

void FUN_080041d4(void)

{
  int iVar1;
  
  iVar1 = FUN_08004cac();
  if (iVar1 == 0) {
    if (DAT_080041f8[1] == 0) {
      *DAT_080041fc = 0x20;
      FUN_08002d40();
      return;
    }
    *DAT_080041f8 = 1;
  }
  return;
}


