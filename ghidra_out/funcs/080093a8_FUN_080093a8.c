// 080093a8 FUN_080093a8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080093a8(void)

{
  char cVar1;
  ushort uVar2;
  bool bVar3;
  char *pcVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  
  pcVar4 = DAT_0800963c;
  bVar3 = false;
  if (*(int *)(DAT_0800963c + 4) == 0) {
    iVar8 = DAT_08009644;
  }
  else {
    iVar8 = DAT_08009640;
  }
  *(undefined2 *)(iVar8 + 0x36) = 0;
  cVar1 = *pcVar4;
  if (cVar1 == '\0') {
    uVar9 = 0;
    do {
      iVar5 = FUN_08002a5c();
      if ((_DAT_e000e018 * iVar5) % 5 == 3) {
        *(ushort *)(iVar8 + 0x36) = *(ushort *)(iVar8 + 0x36) | (ushort)(1 << (uVar9 & 0xff));
      }
      else {
        FUN_08002dec(8,uVar9);
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 0x10);
    uVar2 = *(ushort *)(iVar8 + 0x36);
    if (*(char *)(iVar8 + 0x31) == '\0') {
      if (uVar2 != 0) {
        return;
      }
      iVar5 = FUN_08002a5c();
      *(ushort *)(iVar8 + 0x36) =
           (ushort)(1 << (_DAT_e000e018 * iVar5 & 0xf)) | *(ushort *)(iVar8 + 0x36);
      iVar5 = FUN_08002a5c();
      uVar9 = _DAT_e000e018 * iVar5 & 0xf;
    }
    else {
      *(ushort *)(iVar8 + 0x36) = uVar2 & 0xfff;
      if ((uVar2 & 0xfff) != 0) {
        return;
      }
      iVar5 = FUN_08002a5c();
      *(ushort *)(iVar8 + 0x36) =
           (ushort)(1 << (_DAT_e000e018 * iVar5) % 0xc) | *(ushort *)(iVar8 + 0x36);
      iVar5 = FUN_08002a5c();
      uVar9 = (_DAT_e000e018 * iVar5) % 0xc;
    }
    *(ushort *)(iVar8 + 0x36) = (ushort)(1 << uVar9) | *(ushort *)(iVar8 + 0x36);
  }
  else if (cVar1 == '\x01') {
    uVar9 = 0;
    do {
      iVar5 = FUN_08002a5c();
      if ((_DAT_e000e018 * iVar5) % 0x5a == 0x14) {
        *(ushort *)(iVar8 + 0x36) = *(ushort *)(iVar8 + 0x36) | (ushort)(1 << (uVar9 & 0xff));
      }
      else {
        if (*(char *)(iVar8 + 0x31) == '\0') {
          if ((uVar9 & 3) == 0) {
            iVar5 = FUN_08002a5c();
            if ((_DAT_e000e018 * iVar5 & 7) == 0) goto LAB_08009546;
            uVar6 = FUN_08002a5c();
            if ((uVar6 & _DAT_e000e018 & 1) != 0) {
              *(ushort *)(iVar8 + 0x34) =
                   *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff)) |
                   (ushort)(1 << (uVar9 + 1 & 0xff));
              FUN_08002da4(0x10);
              uVar9 = uVar9 + 3;
              uVar7 = 0x10;
              goto LAB_0800959e;
            }
            *(ushort *)(iVar8 + 0x34) = *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff));
            FUN_08002da4(0x10);
            FUN_08002da4(0x10);
            uVar9 = uVar9 + 3;
            *(ushort *)(iVar8 + 0x34) = *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff));
LAB_080095cc:
            bVar3 = true;
            goto LAB_08009558;
          }
        }
        else if (uVar9 % 3 == 0) {
          iVar5 = FUN_08002a5c();
          if ((_DAT_e000e018 * iVar5 & 7) != 0) {
            uVar6 = FUN_08002a5c();
            if ((uVar6 & _DAT_e000e018 & 1) == 0) {
              *(ushort *)(iVar8 + 0x34) = *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff));
              FUN_08002da4(0xc);
              uVar9 = uVar9 + 2;
              *(ushort *)(iVar8 + 0x34) = *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff));
            }
            else {
              uVar6 = uVar9 & 0xff;
              uVar10 = uVar9 + 1;
              uVar9 = uVar9 + 2;
              *(ushort *)(iVar8 + 0x34) =
                   *(ushort *)(iVar8 + 0x34) | (ushort)(1 << uVar6) | (ushort)(1 << (uVar10 & 0xff))
              ;
              uVar7 = 0xc;
LAB_0800959e:
              FUN_08002da4(uVar7,uVar9);
            }
            goto LAB_080095cc;
          }
LAB_08009546:
          if (bVar3) {
            *(ushort *)(iVar8 + 0x34) = *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff));
            bVar3 = false;
            goto LAB_08009558;
          }
        }
        FUN_08002dec(10,uVar9);
      }
LAB_08009558:
      uVar9 = uVar9 + 1;
    } while (uVar9 < 0x10);
  }
  else if (cVar1 == '\x02') {
    uVar9 = 0;
    do {
      iVar5 = FUN_08002a5c();
      if ((_DAT_e000e018 * iVar5) % 0x1e == 10) {
        *(ushort *)(iVar8 + 0x36) = *(ushort *)(iVar8 + 0x36) | (ushort)(1 << (uVar9 & 0xff));
      }
      else {
        FUN_08002dec(9,uVar9);
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 0x10);
  }
  else if (cVar1 == '\x03') {
    uVar9 = 0;
    do {
      iVar5 = FUN_08002a5c();
      if ((_DAT_e000e018 * iVar5) % 0x23 == 10) {
        *(ushort *)(iVar8 + 0x36) = *(ushort *)(iVar8 + 0x36) | (ushort)(1 << (uVar9 & 0xff));
      }
      else {
        iVar5 = FUN_08002dec(7,uVar9);
        if ((iVar5 == 0) && (uVar9 < 0x10)) {
          uVar9 = uVar9 + 1;
          *(ushort *)(iVar8 + 0x34) = *(ushort *)(iVar8 + 0x34) | (ushort)(1 << (uVar9 & 0xff));
        }
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 0x10);
  }
  return;
}


