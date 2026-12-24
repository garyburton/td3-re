// 08004424 FUN_08004424

void FUN_08004424(void)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  uint *puVar4;
  undefined1 *puVar5;
  uint *puVar6;
  uint *puVar7;
  undefined1 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  char cVar12;
  int iVar13;
  char local_28 [8];
  char local_20 [24];
  char local_8 [4];
  uint local_4;
  
  puVar5 = DAT_08004674;
  puVar4 = DAT_08004670;
  *DAT_08004670 = 0xffffff;
  iVar13 = 0;
  cVar12 = '\0';
  *puVar5 = 2;
  FUN_08002e86();
  FUN_08008764();
  iVar11 = DAT_08004678;
  uVar9 = 0;
  do {
    local_20[uVar9] = '\0';
    uVar9 = uVar9 + 1;
  } while (uVar9 < 0x18);
  uVar9 = 0;
  do {
    local_28[uVar9] = '\0';
    uVar9 = uVar9 + 1;
  } while (uVar9 < 7);
  uVar9 = 0;
  do {
    local_8[uVar9] = '\0';
    uVar9 = uVar9 + 1;
  } while (uVar9 < 4);
  bVar3 = false;
  bVar2 = false;
  while ((*(char *)(iVar11 + 0x18) == '\x03' || (*(char *)(DAT_08004678 + 0x60) == '\x03'))) {
    FUN_08002c54();
    FUN_08005c08();
    FUN_080034d8(5);
  }
  do {
    do {
      do {
      } while (*DAT_0800467c == 0);
      iVar13 = iVar13 + 1;
      *DAT_0800467c = 0;
    } while (iVar13 != 5);
    local_4 = *puVar4;
    iVar13 = 0;
    uVar9 = 0xff;
    bVar1 = true;
    FUN_080035fc();
    FUN_08002c54();
    FUN_08005c08();
    iVar11 = DAT_08004680;
    uVar10 = 0;
    do {
      if (local_20[uVar10] == '\x01') {
        *puVar4 = *puVar4 & ~*(uint *)(iVar11 + uVar10 * 4);
      }
      else {
        bVar1 = false;
      }
      uVar10 = uVar10 + 1;
    } while (uVar10 < 0x18);
    uVar10 = 0;
    do {
      if (2 < *(byte *)(DAT_08004678 + uVar10 * 8)) {
        if (uVar9 != 0xff) {
          uVar9 = 0xfe;
          goto LAB_0800452c;
        }
        uVar9 = uVar10;
        if (bVar1) {
          cVar12 = '\x05';
        }
      }
      uVar10 = uVar10 + 1;
    } while (uVar10 < 0x18);
    if (uVar9 < 0xfe) {
      *puVar4 = *(uint *)(iVar11 + uVar9 * 4) | *puVar4;
      local_20[uVar9] = '\x01';
    }
LAB_0800452c:
    puVar6 = DAT_08004684;
    iVar11 = FUN_08002d60(*DAT_08004684,0,0x19);
    puVar7 = DAT_08004688;
    if (iVar11 != 0) {
      if (*puVar6 < 0xfe2) {
        if (*puVar6 < 0x1e) {
          bVar3 = true;
        }
        if (!bVar2) goto LAB_08004568;
      }
      else {
        bVar2 = true;
      }
      if (bVar3) {
        cVar12 = '\x0f';
      }
    }
LAB_08004568:
    iVar11 = FUN_08002d60(*DAT_08004688,1,0x1e);
    puVar6 = DAT_0800468c;
    if (iVar11 != 0) {
      uVar10 = *puVar7;
      if (uVar10 < 0x300) {
        local_28[0] = '\x01';
      }
      else if (uVar10 < 0x500) {
        local_28[1] = 1;
      }
      else if (uVar10 < 0x6ff) {
        local_28[2] = 1;
      }
      else if (uVar10 < 0x8fe) {
        local_28[3] = 1;
      }
      else if (uVar10 < 0xafd) {
        local_28[4] = 1;
      }
      else if (uVar10 < 0xcfc) {
        local_28[5] = 1;
      }
      else {
        local_28[6] = 1;
      }
      cVar12 = '\x0f';
      uVar10 = 0;
      do {
        if (local_28[uVar10] == '\0') {
          cVar12 = '\0';
          break;
        }
        uVar10 = uVar10 + 1;
      } while (uVar10 < 7);
    }
    iVar11 = FUN_08002d60(*DAT_0800468c,2,0x32);
    if (iVar11 != 0) {
      uVar10 = *puVar6;
      if (uVar10 < 0x4a0) {
        local_8[0] = '\x01';
      }
      else if (uVar10 < 0x7a0) {
        local_8[1] = 1;
      }
      else if (uVar10 < 0xb00) {
        local_8[2] = 1;
      }
      else {
        local_8[3] = 1;
      }
      cVar12 = '\x0f';
      uVar10 = 0;
      do {
        if (local_8[uVar10] == '\0') {
          cVar12 = '\0';
          break;
        }
        uVar10 = uVar10 + 1;
      } while (uVar10 < 4);
    }
    if (uVar9 == 0) {
      uVar8 = 0;
    }
    else if (uVar9 == 0x16) {
      uVar8 = 1;
    }
    else if (uVar9 == 0x17) {
      uVar8 = 2;
    }
    else {
      uVar8 = *DAT_08004674;
    }
    FUN_080074f0(uVar8);
    if (cVar12 != '\0') {
      cVar12 = cVar12 + -1;
      *puVar4 = *puVar4 & 0xfffffffc;
    }
    FUN_08006008(local_4);
  } while( true );
}


