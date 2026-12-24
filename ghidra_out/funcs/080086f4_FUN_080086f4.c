// 080086f4 FUN_080086f4

void FUN_080086f4(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  *DAT_08008748 = 0xffffffff;
  iVar3 = DAT_08008750;
  *DAT_0800874c = 1;
  if ((*(int *)(iVar3 + 0x2c) != 0) &&
     (iVar2 = *(int *)(iVar3 + 0x2c) + -1, *(int *)(iVar3 + 0x2c) = iVar2, iVar2 == 0)) {
    if (*DAT_08008754 != 0) {
      FUN_08008004();
    }
    *(int *)(iVar3 + 0x28) = *(int *)(iVar3 + 0x28) + 1;
  }
  if (((*DAT_08008758 != 0) &&
      (iVar3 = *DAT_08008758 + -1, *DAT_08008758 = iVar3, piVar1 = DAT_0800875c, iVar3 == 0)) &&
     (*DAT_0800875c != 0)) {
    *DAT_08008760 = 0x20;
    FUN_08002d40();
    *piVar1 = 0;
  }
  return;
}


