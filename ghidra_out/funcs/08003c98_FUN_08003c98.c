// 08003c98 FUN_08003c98

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08003c98(void)

{
  undefined4 *puVar1;
  
  if (*DAT_08003cdc != 0) {
    FUN_080081ac(0);
  }
  if (*DAT_08003ce0 == '\0') {
    puVar1 = DAT_08003ce4 + 4;
  }
  else {
    puVar1 = DAT_08003ce4;
  }
  *puVar1 = 0x20;
  FUN_08006644();
  *(undefined4 *)(DAT_08003ce8 + 4) = 1;
  _DAT_40000034 = 0x419f;
  FUN_080034d8(1);
  FUN_08009a70(0x61);
  return;
}


