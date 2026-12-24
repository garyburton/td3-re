// 0800ab54 FUN_0800ab54

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800ab54(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  if (*DAT_0800ab98 != 0) {
    FUN_080081ac(0);
  }
  *DAT_0800ab9c = 0x20;
  FUN_08006644();
  FUN_08003374(0);
  iVar4 = DAT_0800aba4;
  iVar3 = DAT_0800aba0;
  uVar5 = 0;
  do {
    iVar2 = uVar5 * 4;
    iVar1 = uVar5 * 4;
    uVar5 = uVar5 + 1;
    *(undefined4 *)(iVar4 + iVar2 + 0x10) = *(undefined4 *)(iVar3 + iVar1);
  } while (uVar5 < 5);
  *(undefined4 *)(iVar4 + 8) = 1;
  _DAT_40000034 = *(undefined4 *)(iVar4 + 0x10);
  return;
}


