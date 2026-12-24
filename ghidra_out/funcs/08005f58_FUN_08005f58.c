// 08005f58 FUN_08005f58

/* WARNING: Removing unreachable block (ram,0x08007ed4) */
/* WARNING: Removing unreachable block (ram,0x08007eda) */
/* WARNING: Removing unreachable block (ram,0x08007ee2) */

void FUN_08005f58(void)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  uint uVar11;
  
  if (*DAT_08005f9c < 2) {
    if (*DAT_08005fa0 != 0) {
LAB_08005f84:
      FUN_080081ac(0);
      return;
    }
    pcVar3 = DAT_08005fa4;
    pcVar3[0x20] = '\0';
    pcVar3[0x21] = '\0';
    pcVar3[0x22] = '\0';
    pcVar3[0x23] = '\0';
    FUN_08002f00();
    FUN_080034ac();
    FUN_08007800();
  }
  else {
    if (*DAT_08005fa4 != '\0') {
      return;
    }
    if (*DAT_08005fa0 != 0) goto LAB_08005f84;
  }
  iVar6 = DAT_08007fac;
  if (*(int *)(DAT_08007fac + 0x34) == 0) {
    FUN_08003920();
    puVar5 = DAT_08003eb0;
    iVar4 = DAT_08003eac;
    if (*(char *)(iVar6 + 0x44) != '\0') {
      if (*DAT_08003ea8 == '\0') {
        *(undefined4 *)(DAT_08003eac + 0xc) = 0;
        *puVar5 = 1;
        *(undefined4 *)(iVar4 + 8) = 0;
        *(undefined4 *)(iVar4 + 0x10) = 1;
        *(undefined4 *)(iVar4 + 0x14) = 0;
        iVar6 = DAT_08003eb8;
        *(undefined4 *)(iVar4 + 0x2c) = *DAT_08003eb4;
        cVar1 = *(char *)(iVar6 + 0x44);
        if (cVar1 == '\x03') {
          *(undefined1 *)(iVar6 + 0x48) = 1;
          *(undefined4 *)(iVar4 + 0x44) = 1;
          return;
        }
        if ((cVar1 == '\x01') || (cVar1 == '\x02')) {
          *DAT_08003ebc = 0x18;
        }
      }
      return;
    }
    FUN_08008a88();
    FUN_080066f8();
    iVar8 = DAT_08007fc0;
    piVar7 = DAT_08007fbc;
    iVar4 = DAT_08007fb8;
    if ((*(byte *)(DAT_08007fb8 + 0x36) & 1) == 0) {
      uVar11 = *(byte *)(DAT_08007fb8 + 1) & 0x7f;
      FUN_0800767c(uVar11 + *DAT_08007fbc);
      if (*(char *)(iVar4 + 0x11) == '\0') {
        *DAT_08007fdc = 8;
        uVar10 = 0x50;
      }
      else {
        uVar10 = 0x70;
        *(undefined4 *)(iVar8 + 0x3c) = 1;
      }
      if (*(char *)(iVar4 + 0x21) == '\0') {
        *(undefined4 *)(iVar8 + 0x28) = 0;
      }
      else {
        *(undefined4 *)(iVar8 + 0x28) = 1;
      }
      FUN_0800427c(0x19);
      FUN_08007e04(uVar11,uVar10);
      *(undefined4 *)(iVar8 + 0x14) = 1;
      *(undefined4 *)(iVar8 + 8) = 1;
      *(undefined4 *)(iVar8 + 0xc) = 0;
    }
    else {
      *(undefined4 *)(DAT_08007fc0 + 0x14) = 0;
    }
    FUN_08006170();
    iVar9 = DAT_08007fcc;
    *DAT_08007fc4 = 1;
    *(undefined4 *)(iVar8 + 0x34) = 0;
    *(undefined4 *)(iVar8 + 0x20) = 0;
    *(int *)(iVar8 + 0x2c) = *piVar7;
    *(undefined1 *)(iVar9 + 0x10) = *(undefined1 *)(DAT_08007fc8 + 0x10);
    *DAT_08007fd0 = 0;
    *DAT_08007fd4 = 0;
    *(undefined4 *)(iVar8 + 0x10) = 1;
    *(undefined4 *)(iVar6 + 0x28) = 0;
    *(undefined4 *)(iVar8 + 0x4c) = 0;
    bVar2 = *(byte *)(iVar4 + 0x31);
    *(undefined4 *)(iVar8 + 0x54) = 1;
    *(uint *)(iVar8 + 0x40) = (uint)bVar2;
    *DAT_08007fd8 = *DAT_08007fd8 | 4;
    FUN_08003e40();
    if (*(char *)(iVar4 + 0x32) == '\x01') {
      FUN_080080cc();
    }
    if (*DAT_08007fe0 != 0) {
      *DAT_08007fe0 = 1;
    }
  }
  return;
}


