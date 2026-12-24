// 08009a3c FUN_08009a3c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08009a3c(void)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = 10000;
  do {
    bVar3 = iVar2 == 0;
    iVar2 = iVar2 + -1;
    if (bVar3) {
      uVar1 = 0;
      _DAT_50000010 = 0x420;
      do {
        uVar1 = uVar1 + 1;
      } while (uVar1 < 0x7d1);
      return;
    }
  } while (*DAT_08009a54 == 0);
  return;
}


