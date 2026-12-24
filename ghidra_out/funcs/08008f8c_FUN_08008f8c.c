// 08008f8c FUN_08008f8c

/* WARNING: Removing unreachable block (ram,0x080043f4) */
/* WARNING: Removing unreachable block (ram,0x080043f8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008f8c(void)

{
  char cVar1;
  char *pcVar2;
  byte *pbVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  char *pcVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  byte bVar12;
  uint uVar13;
  
  pcVar7 = DAT_08009164;
  puVar6 = DAT_08009158;
  puVar5 = DAT_08009154;
  iVar4 = DAT_08009150;
  iVar11 = DAT_08009148;
  if (*(char *)(DAT_0800913c + 0xb8) != '\x04') {
    return;
  }
  cVar1 = *DAT_08009140;
  pcVar2 = DAT_08009144;
  if (cVar1 == '\x03') {
    if (*DAT_08009144 == '\x01') {
      if (*DAT_08009158 < (uint)*(byte *)(DAT_08009150 + 0x32)) {
        iVar11 = DAT_08009150 + *DAT_08009158;
        pcVar2[0x18] = '\x01';
        pcVar2[0x19] = '\0';
        pcVar2[0x1a] = '\0';
        pcVar2[0x1b] = '\0';
        uVar13 = (uint)*(byte *)(iVar11 + 1);
        iVar11 = 0xd;
        if ((-1 < (int)(uVar13 << 0x18)) && (uVar13 != 0x30)) {
          iVar11 = uVar13 % 0xc + 1;
        }
        *DAT_0800915c = iVar11;
        FUN_0800767c(uVar13 & 0x7f);
        uVar9 = *puVar6;
        if (*(char *)(uVar9 + iVar4 + 0x11) != '\0') {
          *DAT_08009160 = 1;
          *puVar5 = *puVar5 | 0x40;
        }
        if (*(char *)(uVar9 + iVar4 + 0x21) != '\0') {
          *puVar5 = *puVar5 | 0x20;
        }
        FUN_080041d4();
        FUN_08006ddc(uVar13);
      }
    }
    else if (((*DAT_08009144 == '\x02') && (*DAT_08009164 != '\0')) &&
            (uVar13 = *DAT_08009168, uVar13 < *(byte *)(DAT_08009150 + 0x32))) {
      pcVar2[0x18] = '\x01';
      pcVar2[0x19] = '\0';
      pcVar2[0x1a] = '\0';
      pcVar2[0x1b] = '\0';
      *pcVar7 = '\x01';
      uVar9 = 1 << (uVar13 & 0xff);
      uVar13 = *DAT_08009154;
      if ((*(ushort *)(iVar4 + 0x36) & uVar9) == 0) {
        if ((*(ushort *)(iVar4 + 0x34) & uVar9) == 0) {
          uVar13 = uVar13 | 0x100;
        }
        else {
          uVar13 = uVar13 | 0x200;
        }
      }
      else {
        uVar13 = uVar13 | 0x40;
      }
      *puVar5 = uVar13;
    }
  }
  else if (cVar1 == '\0') {
    iVar8 = FUN_08009648();
    iVar4 = DAT_0800913c;
    *DAT_0800916c = 1;
    pcVar2[0x20] = '\0';
    pbVar3 = DAT_08009170;
    pcVar2[0x21] = '\0';
    pcVar2[0x22] = '\0';
    pcVar2[0x23] = '\0';
    for (uVar13 = 0; iVar10 = *(int *)(iVar4 + 0xdc),
        uVar13 < (*(int *)(iVar4 + 0xe0) - iVar10) + 1U; uVar13 = uVar13 + 1) {
      bVar12 = *pbVar3;
      if (0xf9 < bVar12) {
        bVar12 = 0xf9;
        *pbVar3 = 0xf9;
      }
      uVar9 = (uint)bVar12;
      *(char *)(iVar11 + uVar9) =
           (char)iVar10 + (char)uVar13 + *(char *)(iVar4 + 0xe4) * '\b' | *DAT_08009174 << 4;
      FUN_08003b06(uVar9 + iVar8,iVar11 + uVar9,1);
      *pbVar3 = *pbVar3 + 1;
    }
    if (*DAT_08009178 != 0) {
      *DAT_08009178 = 0;
      *(byte *)(iVar11 + 0xfa) = *pbVar3 - 1;
      iVar11 = FUN_08009648();
      FUN_08003b06(iVar11 + 0xfa,DAT_08009148 + 0xfa,1);
    }
    if (0xf9 < *pbVar3) {
      *pbVar3 = 0xf9;
    }
    FUN_080034ac();
  }
  else if (cVar1 == '\x01') {
    if ((*DAT_0800914c != 0) && (*(byte *)(DAT_08009148 + 0xfb) < *(byte *)(DAT_08009148 + 0xfa))) {
      *DAT_0800917c = 1;
    }
  }
  else if (*DAT_0800914c == 0) {
    pcVar2[0x24] = ',';
    pcVar2[0x25] = '\x01';
    pcVar2[0x26] = '\0';
    pcVar2[0x27] = '\0';
    FUN_080076b4();
    FUN_0800427c(0x23);
  }
  pbVar3 = DAT_08004418;
  if (*(int *)(DAT_08004418 + 8) != 0 || *(int *)(DAT_08004418 + 4) != 0) {
    if (1 < *DAT_08004418) {
      *DAT_08004418 = *DAT_08004418 - 1;
    }
    _DAT_40000034 = *(undefined4 *)(DAT_0800441c + (uint)*pbVar3 * 4 + -4);
  }
  return;
}


