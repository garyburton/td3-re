// 08003dbc FUN_08003dbc

void FUN_08003dbc(void)

{
  int iVar1;
  
  iVar1 = DAT_08003dfc;
  if ((*DAT_08003dec == '\0') && ((*DAT_08003df0 == 0 && *DAT_08003df4 == 0) && *DAT_08003df8 == 0))
  {
    *(undefined4 *)(DAT_08003dfc + 0x34) = 1;
    *(undefined4 *)(iVar1 + 0x38) = 0;
    iVar1 = DAT_08003db8;
    *(undefined1 *)(DAT_08003db8 + 2) = 3;
    *(undefined4 *)(iVar1 + 0x18) = 0x96;
    *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar1 + 4);
    return;
  }
  return;
}


