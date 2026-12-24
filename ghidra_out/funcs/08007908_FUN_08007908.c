// 08007908 FUN_08007908

void FUN_08007908(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = DAT_08007984;
  if ((*(char *)(DAT_0800797c + 0x44) != '\0') && (*DAT_08007980 == 0)) {
    return;
  }
  iVar2 = FUN_08002d60(*(undefined4 *)(DAT_08007984 + 8),0,0xf);
  if (iVar2 == 0) {
    return;
  }
  uVar3 = *(uint *)(iVar4 + 8);
  if (uVar3 < 0xfe2) {
    if (uVar3 < 0x1e) {
      iVar4 = 0x28;
    }
    else if (uVar3 < 0x7f0) {
      iVar4 = (uVar3 * 0x50) / 0x7d2 + 0x28;
    }
    else {
      iVar4 = ((uVar3 - 0x7f0) * 0xb4) / 0x7f1 + 0x78;
    }
  }
  else {
    iVar4 = 300;
  }
  *DAT_08007988 = iVar4;
  piVar1 = DAT_080093a4;
  iVar4 = DAT_080093a0;
  if ((*(char *)(DAT_0800939c + 0x44) == '\0') || (*(int *)(DAT_080093a0 + 4) != *DAT_080093a4)) {
    FUN_08008258();
    *(int *)(iVar4 + 4) = *piVar1;
    return;
  }
  return;
}


