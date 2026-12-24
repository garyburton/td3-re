// 08006fac FUN_08006fac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08006fac(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined1 local_40 [16];
  undefined1 local_30 [16];
  
  iVar7 = DAT_08007064;
  iVar6 = DAT_08007060;
  uVar5 = 0;
  if (*(int *)(DAT_0800705c + 4) == 0) {
    iVar7 = DAT_08007060;
  }
  else {
    uVar1 = 0;
    do {
      *(undefined1 *)(iVar7 + uVar1) = *(undefined1 *)(iVar6 + uVar1);
      uVar1 = uVar1 + 1;
    } while (uVar1 < 0x38);
    iVar7 = DAT_08007064;
  }
  uVar4 = 1;
  for (uVar1 = 0; uVar1 < *(byte *)(iVar6 + 0x32); uVar1 = uVar1 + 1) {
    if ((*(ushort *)(iVar6 + 0x34) & uVar4) != 0) {
      uVar5 = uVar5 + 1;
    }
    uVar4 = uVar4 << 1;
  }
  if (0x10 < uVar5) {
    uVar5 = 1;
  }
  for (uVar1 = 0; uVar1 < uVar5; uVar1 = uVar1 + 1) {
    local_40[uVar1] = *(undefined1 *)(iVar6 + uVar1 + 1);
  }
  iVar6 = 0;
  for (uVar1 = uVar5; uVar1 != 0; uVar1 = uVar1 - 1) {
    iVar2 = FUN_08002a5c();
    uVar3 = _DAT_e000e018 * iVar2 - uVar1 * ((uint)(_DAT_e000e018 * iVar2) / uVar1);
    local_30[iVar6] = local_40[uVar3];
    for (; uVar3 < uVar1; uVar3 = uVar3 + 1) {
      local_40[uVar3] = local_40[uVar3 + 1];
    }
    iVar6 = iVar6 + 1;
  }
  for (uVar1 = 0; uVar1 < uVar5; uVar1 = uVar1 + 1) {
    *(undefined1 *)(iVar7 + uVar1 + 1) = local_30[uVar1];
  }
  return;
}


