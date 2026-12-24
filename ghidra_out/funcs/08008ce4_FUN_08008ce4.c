// 08008ce4 FUN_08008ce4

void FUN_08008ce4(void)

{
  char cVar1;
  uint *puVar2;
  int *piVar3;
  uint *puVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined4 uVar9;
  
  uVar9 = DAT_08008e9c;
  iVar6 = FUN_0800c100(DAT_08008e9c,2);
  if (iVar6 != 1) {
    return;
  }
  uVar7 = FUN_0800bb26(uVar9,0);
  puVar2 = DAT_08008ea0;
  DAT_08008ea0[1] = uVar7;
  FUN_0800c0f8(uVar9,2);
  puVar4 = DAT_08008ea8;
  piVar3 = DAT_08008ea4;
  if ((char)puVar2[0x11] != '\x03') {
    return;
  }
  if ((char)puVar2[0x12] == '\x01') {
    FUN_08008528();
    *(undefined1 *)(puVar2 + 0x12) = 2;
    puVar2[10] = 1;
    puVar2[0xc] = 0;
    *puVar2 = puVar2[1];
    *puVar4 = 0;
    puVar4[1] = 0;
    cVar1 = *(char *)((int)puVar2 + 0x45);
    if (cVar1 == '\0') {
      puVar2[4] = 1;
    }
    else {
      if (cVar1 != '\x01') {
        if ((cVar1 == '\x02') || (cVar1 == '\x03')) {
          puVar2[0x10] = 0;
          *piVar3 = *piVar3 + 1;
          return;
        }
        return;
      }
      puVar2[4] = 3;
    }
    puVar2[0x10] = puVar2[0xf];
    return;
  }
  if ((char)puVar2[0x12] != '\x02') {
    return;
  }
  uVar8 = *puVar2;
  uVar7 = puVar2[1];
  if (uVar8 < uVar7) {
    iVar6 = -uVar8;
  }
  else {
    iVar6 = 0xffff - uVar8;
  }
  uVar8 = uVar7 + iVar6;
  *puVar2 = uVar7;
  piVar5 = DAT_08008eb4;
  cVar1 = *(char *)((int)puVar2 + 0x45);
  if (cVar1 == '\0') {
    *DAT_08008eac = 3;
    if (puVar2[4] != 0) {
      FUN_08007ca4();
      FUN_08007d40();
    }
    FUN_08007ce4();
    FUN_08007d40();
    puVar2[0xf] = uVar8 >> 1;
    puVar2[4] = 1;
    uVar9 = 4;
    puVar2[0x10] = uVar8 >> 1;
    goto LAB_08008e1a;
  }
  if (cVar1 != '\x01') {
    if (cVar1 == '\x02') {
      if (*DAT_08008eb0 == 1) {
        FUN_08008294();
      }
      uVar7 = *puVar4;
      *puVar4 = uVar7 + 1;
      *piVar3 = *piVar3 + 1;
      puVar4[1] = puVar4[1] + uVar8;
      if (uVar7 + 1 < puVar2[7]) {
        return;
      }
    }
    else {
      if (cVar1 != '\x03') {
        return;
      }
      if (*DAT_08008eb0 == 1) {
        FUN_08008294();
      }
      uVar7 = *puVar4 + 1;
      *puVar4 = uVar7;
      if ((uVar7 & 1) == 0) {
        *piVar3 = *piVar3 + 1;
      }
      puVar4[1] = puVar4[1] + uVar8;
      if (uVar7 < puVar2[7] << 1) {
        return;
      }
    }
    if (*piVar5 == 0) {
      FUN_08007fe4();
    }
    else {
      FUN_08009180();
    }
    FUN_08007d40();
    FUN_08003ec0(puVar4[1],(int)(0x18 / (ulonglong)puVar2[7]));
    *puVar4 = 0;
    puVar4[1] = 0;
    return;
  }
  *DAT_08008eac = 3;
  uVar7 = puVar2[4];
  if (uVar7 == 0) {
LAB_08008e08:
    FUN_08007ce4();
    FUN_08007d40();
    puVar2[0xf] = uVar8 >> 2;
    puVar2[4] = 3;
    puVar2[0x10] = uVar8 >> 2;
  }
  else {
    if (uVar7 == 1) {
LAB_08008e00:
      FUN_08007ca4();
      FUN_08007d40();
      goto LAB_08008e08;
    }
    if (uVar7 == 2) {
LAB_08008df8:
      FUN_08007ce4();
      FUN_08007d40();
      goto LAB_08008e00;
    }
    if (uVar7 == 3) {
      FUN_08007ca4();
      FUN_08007d40();
      goto LAB_08008df8;
    }
  }
  uVar9 = 2;
LAB_08008e1a:
  FUN_08003ec0(uVar8,uVar9);
  return;
}


