// 08009180 FUN_08009180

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08009180(void)

{
  byte bVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  
  pcVar2 = DAT_08009240;
  iVar3 = DAT_0800923c;
  bVar1 = *(byte *)(DAT_0800923c + 0x32);
  if (*(uint *)(DAT_08009240 + 8) < (uint)bVar1 * 2 - 1) {
    uVar7 = *(uint *)(DAT_08009240 + 8) + 1;
    *(uint *)(DAT_08009240 + 8) = uVar7;
  }
  else {
    if (*DAT_08009240 == '\x02') {
      *DAT_08009298 = 0x20;
      puVar4 = DAT_080092a0;
      *(undefined4 *)(DAT_0800929c + 4) = 0;
      *puVar4 = 1;
      *DAT_080092a4 = 1;
      *DAT_080092a8 = 0;
      *DAT_080092ac = 0;
      *DAT_080092b0 = 1;
      *DAT_080092b4 = 1;
      *DAT_080092b8 = 0;
      *DAT_080092c0 = *DAT_080092bc;
      FUN_080039fc();
      return;
    }
    if (*DAT_08009240 == '\x01') {
      *DAT_08009240 = '\x02';
    }
    puVar5 = DAT_08009248;
    puVar4 = DAT_08009244;
    pcVar2[8] = '\0';
    pcVar2[9] = '\0';
    pcVar2[10] = '\0';
    pcVar2[0xb] = '\0';
    *puVar5 = *puVar4;
    uVar7 = 0;
    *DAT_0800924c = 0;
  }
  iVar8 = *DAT_08009258;
  if (uVar7 == *(uint *)(pcVar2 + 0xc) * (uVar7 / *(uint *)(pcVar2 + 0xc))) {
    if (uVar7 == 0) {
      _DAT_40000034 = (uint)*(ushort *)(DAT_08009250 + 0x48);
    }
    else {
      _DAT_40000034 = (uint)*(ushort *)(DAT_08009250 + 0x60);
    }
  }
  else {
    if (iVar8 == 0) {
      DAT_08009254[4] = 0x20;
      goto LAB_08009214;
    }
    _DAT_40000034 = (uint)*(ushort *)(DAT_08009250 + *(int *)(pcVar2 + 0x10) * 2);
  }
  *DAT_08009254 = 0x20;
LAB_08009214:
  puVar6 = DAT_0800925c;
  uVar7 = uVar7 + 1 >> 1;
  *DAT_0800925c = uVar7;
  if (bVar1 <= uVar7) {
    *puVar6 = 0;
  }
  if (iVar8 != 0) {
    *(ushort *)(iVar3 + 0x36) = *(ushort *)(iVar3 + 0x36) & ~(ushort)(1 << (sbyte)*puVar6);
  }
  return;
}


