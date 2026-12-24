// 0800767c FUN_0800767c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800767c(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char cVar5;
  char in_CY;
  
  iVar1 = DAT_0800834c;
  uVar2 = (uint)*(ushort *)(DAT_080076a8 + param_1 * 2 + -0x18);
  if (*DAT_080076ac == 0) {
    _DAT_48000028 = 8;
    *(undefined4 *)(DAT_080076b0 + 0xc) = 0;
    _DAT_40000034 = uVar2;
    return;
  }
  cVar5 = '\x01';
  if (*DAT_08008348 == '\0') {
    uVar3 = FUN_0800d3a4(_DAT_40000034);
    *(undefined4 *)(iVar1 + 4) = uVar3;
    uVar4 = FUN_0800d3a4(uVar2);
    *(undefined4 *)(iVar1 + 8) = uVar4;
    FUN_0800d2fc(uVar3,uVar4);
    if (cVar5 == '\0') {
      FUN_0800d5cc(*(undefined4 *)(iVar1 + 4),*(undefined4 *)(iVar1 + 8));
      if (in_CY == '\0') {
        *(undefined4 *)(iVar1 + 0x10) = 0;
      }
      else {
        *(undefined4 *)(iVar1 + 0x10) = 1;
      }
      *(undefined4 *)(iVar1 + 0xc) = 1;
    }
    else {
      *(undefined4 *)(iVar1 + 0xc) = 0;
    }
  }
  else {
    _DAT_48000018 = 8;
    _DAT_40000034 = uVar2;
  }
  return;
}


