// 08007dd0 FUN_08007dd0

void FUN_08007dd0(void)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = DAT_08007df8;
  piVar1 = DAT_08007df4;
  if (*DAT_08007df4 != 0) {
    FUN_08007d90(*DAT_08007df8);
    puVar3 = DAT_08007dfc;
    *piVar1 = 0;
    *puVar3 = 1;
    *puVar2 = *DAT_08007e00;
  }
  return;
}


