// 0800cde8 FUN_0800cde8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800cde8(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  uVar2 = _DAT_50000020;
  _DAT_50000018 = _DAT_50000018 & 0xffffffef;
  uVar5 = (_DAT_50000020 & 0x7fff) >> 4;
  uVar4 = _DAT_50000020 & 0xf;
  uVar1 = _DAT_50000020 & 0x1ffff;
  if ((uVar4 == 1) && ((*(uint *)(&DAT_50000b10 + uVar4 * 0x20) & DAT_0800ce98) == 0)) {
    *(uint *)(DAT_0800ce9c + 0xb00) = *(uint *)(DAT_0800ce9c + 0xb00) & 0x3fffffff | 0x8000000;
  }
  iVar6 = param_1 + uVar4 * 0x18;
  switch((uVar2 & 0x1fffff) >> 0x11) {
  default:
    goto switchD_0800ce44_caseD_0;
  case 1:
  case 3:
  case 4:
    if (uVar5 != 0) {
      return 0;
    }
    goto switchD_0800ce44_caseD_0;
  case 2:
    if (uVar5 == 0) goto switchD_0800ce44_caseD_0;
    FUN_0800c428(*(undefined4 *)(iVar6 + 0xa4),uVar5);
    *(uint *)(iVar6 + 0xa4) = *(int *)(iVar6 + 0xa4) + uVar5;
    iVar3 = *(int *)(iVar6 + 0xac) + uVar5;
    break;
  case 6:
    *DAT_0800cea0 = *DAT_0800cea0 | 0x20000;
    if (((uVar4 != 0) || (uVar5 != 8)) || (uVar1 >> 0xf != 0)) goto switchD_0800ce44_caseD_0;
    FUN_0800c428(param_1 + 0x24,8);
    iVar3 = *(int *)(iVar6 + 0xac) + 8;
  }
  *(int *)(iVar6 + 0xac) = iVar3;
switchD_0800ce44_caseD_0:
  _DAT_50000018 = _DAT_50000018 | 0x10;
  return 1;
}


