// 0800695c FUN_0800695c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800695c(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  char cVar10;
  
  iVar2 = DAT_08006b38;
  iVar7 = 1;
  if (*(int *)(DAT_08006b2c + 4) == 0) {
    iVar6 = DAT_08006b34;
  }
  else {
    iVar6 = DAT_08006b30;
  }
  cVar10 = *DAT_08006b2c;
  if (cVar10 == '\0') {
    bVar1 = true;
    uVar8 = 0;
    do {
      iVar2 = FUN_08002a5c();
      uVar9 = (_DAT_e000e018 * iVar2) % 0x25;
      uVar4 = uVar9 + 0xc;
      *(char *)(iVar6 + uVar8 + 1) = (char)uVar4;
      if (((bVar1) && (iVar2 = FUN_08002a5c(), (_DAT_e000e018 * iVar2) % 5 == 3)) && (uVar8 < 0x10))
      {
        uVar8 = uVar8 + 1;
        uVar3 = FUN_08002a5c();
        cVar10 = (char)uVar9;
        if ((uVar3 & 1) == 0) {
          if (uVar4 < 0x25) goto LAB_080069f8;
LAB_080069fe:
          cVar10 = cVar10 + '\v';
        }
        else {
          if (0x17 < uVar4) goto LAB_080069fe;
LAB_080069f8:
          cVar10 = cVar10 + '\r';
        }
        *(char *)(iVar6 + uVar8 + 1) = cVar10;
        bVar1 = false;
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 < 0x10);
  }
  else if (cVar10 == '\x01') {
    uVar8 = 0;
    do {
      iVar7 = FUN_08002a5c();
      iVar5 = iVar6 + uVar8;
      uVar8 = uVar8 + 1;
      *(undefined1 *)(iVar5 + 1) = *(undefined1 *)(iVar2 + (_DAT_e000e018 * iVar7) % 0x13);
    } while (uVar8 < 0x10);
  }
  else if (cVar10 == '\x02') {
    if (*(char *)(iVar6 + 0x31) == '\0') {
      uVar8 = *(byte *)(iVar6 + 0x32) - 4;
    }
    else {
      uVar8 = *(byte *)(iVar6 + 0x32) - 3;
    }
    iVar2 = FUN_08002a5c();
    *(undefined1 *)(iVar6 + 1) =
         *(undefined1 *)(DAT_08006b38 + 0x13 + (_DAT_e000e018 * iVar2) % 0xc);
    for (uVar9 = 1; uVar9 < uVar8; uVar9 = uVar9 + 1) {
      uVar4 = 1 << (uVar9 & 0xff);
      if (((*(ushort *)(iVar6 + 0x34) & uVar4) != 0) && ((*(ushort *)(iVar6 + 0x36) & uVar4) == 0))
      {
        iVar2 = FUN_08002a5c();
        if ((_DAT_e000e018 * iVar2 & 3) == 0) {
          iVar2 = FUN_08002a5c();
          if ((_DAT_e000e018 * iVar2) % 3 == 0) {
            uVar4 = FUN_08002a5c();
            if ((uVar4 & _DAT_e000e018 & 1) == 0) {
              cVar10 = *(char *)(iVar6 + 1) + -5;
            }
            else {
              cVar10 = *(char *)(iVar6 + 1) + '\a';
            }
          }
          else if ((_DAT_e000e018 & 1) == 0) {
            cVar10 = *(char *)(iVar6 + 1) + -0xc;
          }
          else {
            cVar10 = *(char *)(iVar6 + 1) + '\f';
          }
        }
        else {
          cVar10 = *(char *)(iVar6 + 1);
        }
        *(char *)(iVar6 + iVar7 + 1) = cVar10;
        iVar7 = iVar7 + 1;
      }
    }
    for (; uVar9 < *(byte *)(iVar6 + 0x32); uVar9 = uVar9 + 1) {
      iVar2 = iVar6 + iVar7;
      iVar7 = iVar7 + 1;
      *(char *)(iVar2 + 1) = (char)(_DAT_e000e018 % 5) + -2 + *(char *)(iVar6 + 1);
      iVar2 = FUN_08002a5c();
      if ((_DAT_e000e018 * iVar2) % 0x32 == 10) {
        *(ushort *)(iVar6 + 0x36) = *(ushort *)(iVar6 + 0x36) | (ushort)(1 << (uVar9 & 0xff));
      }
      else {
        FUN_08002dec(7,uVar9);
      }
    }
  }
  else if (cVar10 == '\x03') {
    uVar8 = 0;
    do {
      iVar2 = FUN_08002a5c();
      iVar7 = iVar6 + uVar8;
      uVar8 = uVar8 + 1;
      *(char *)(iVar7 + 1) = (char)((_DAT_e000e018 * iVar2) % 0x25) + '\f';
    } while (uVar8 < 0x10);
  }
  return;
}


