// 08004fd8 FUN_08004fd8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004fd8(void)

{
  char cVar1;
  ushort uVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 *puVar6;
  uint *puVar7;
  uint *puVar8;
  undefined4 *puVar9;
  byte *pbVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  byte bVar15;
  uint uVar16;
  byte bVar17;
  
  iVar13 = DAT_080053e8;
  pcVar3 = DAT_080053e4;
  puVar7 = DAT_080053e0;
  puVar6 = DAT_080053dc;
  cVar1 = DAT_080053d4[0xb8];
  uVar16 = *DAT_080053d8;
  if (cVar1 == '\x01') {
    DAT_080053d4[0xb8] = '\0';
    puVar9 = DAT_080053fc;
    pcVar4 = DAT_080053ec;
    if (*pcVar3 == '\0') {
      if ((*(uint *)(pcVar3 + 0x18) & uVar16) != 0) {
        FUN_080041a8();
      }
    }
    else if (*pcVar3 == '\x01') {
      if (*DAT_080053f4 < (uint)*(byte *)(DAT_080053e8 + 0x32)) {
        *DAT_080053f4 = *DAT_080053f4 + 1;
      }
      FUN_080041a8();
      *DAT_080053f8 = 8;
      puVar9 = DAT_080053fc;
      *puVar6 = 2;
      *puVar9 = 0;
      pcVar3[8] = '\x01';
      pcVar3[9] = '\0';
      pcVar3[10] = '\0';
      pcVar3[0xb] = '\0';
    }
    else if (*DAT_080053ec != '\0') {
      if (*DAT_080053f0 < *(byte *)(DAT_080053e8 + 0x32) - 1) {
        *DAT_080053f0 = *DAT_080053f0 + 1;
      }
      else {
        *pcVar3 = '\0';
        *puVar6 = 2;
        *puVar9 = 0;
        *pcVar4 = '\x02';
      }
    }
    pcVar3[0x18] = '\0';
    pcVar3[0x19] = '\0';
    pcVar3[0x1a] = '\0';
    pcVar3[0x1b] = '\0';
    *puVar7 = *puVar7 & 0xfffffc9f;
  }
  else if (cVar1 == '\x03') {
    DAT_080053d4[0xb8] = '\x04';
    puVar8 = DAT_08005404;
    pcVar4 = DAT_08005400;
    if (uVar16 != 0) {
      pcVar3[0x18] = '\x01';
      pcVar3[0x19] = '\0';
      pcVar3[0x1a] = '\0';
      pcVar3[0x1b] = '\0';
      uVar16 = *puVar8;
      if (*pcVar4 == '\0') {
        if ((uVar16 == 0) && (*DAT_08005408 != 0)) {
          *pcVar4 = '\x01';
        }
        else {
          *pcVar4 = '\x02';
        }
      }
      uVar16 = 1 << (uVar16 & 0xff);
      if ((*(ushort *)(iVar13 + 0x34) & uVar16) == 0) {
        uVar2 = (ushort)uVar16;
        *(ushort *)(iVar13 + 0x36) = *(ushort *)(iVar13 + 0x36) & ~uVar2;
        *(ushort *)(iVar13 + 0x34) = *(ushort *)(iVar13 + 0x34) | uVar2;
        if (*DAT_0800540c < 0x10) {
          uVar16 = *DAT_0800540c + 1;
          *DAT_0800540c = uVar16;
        }
        else {
          uVar16 = 0;
          *DAT_0800540c = 0;
        }
        iVar13 = (*(byte *)(uVar16 + iVar13 + 1) & 0x7f) - 0xc;
        *DAT_08005410 = iVar13;
        _DAT_40000034 = (uint)*(ushort *)(DAT_08005414 + iVar13 * 2);
      }
      *DAT_080053f8 = 0x20;
      return;
    }
    piVar14 = (int *)(DAT_080053d4 + 0xe8);
    pcVar4 = DAT_080053d4;
    if (*piVar14 == 1) {
      *piVar14 = 0;
      pcVar4[0xec] = '\0';
      pcVar4[0xed] = '\0';
      pcVar4[0xee] = '\0';
      pcVar4[0xef] = '\0';
      FUN_08003dbc();
    }
    else {
      *piVar14 = 2;
      pcVar4[0xec] = '\x0f';
      pcVar4[0xed] = '\0';
      pcVar4[0xee] = '\0';
      pcVar4[0xef] = '\0';
      FUN_08003e40();
    }
  }
  else if (cVar1 == '\x05') {
    DAT_080053d4[0xb8] = '\x06';
  }
  pcVar4 = DAT_080053d4;
  cVar1 = DAT_080053d4[8];
  if (cVar1 == '\x01') {
    DAT_080053d4[8] = '\0';
  }
  else if (cVar1 == '\x03') {
    DAT_080053d4[8] = '\x04';
    if (*(int *)(pcVar4 + 0xf0) == 1) {
      pcVar4[0xf0] = '\0';
      pcVar4[0xf1] = '\0';
      pcVar4[0xf2] = '\0';
      pcVar4[0xf3] = '\0';
      pcVar4[0xf4] = '\0';
      pcVar4[0xf5] = '\0';
      pcVar4[0xf6] = '\0';
      pcVar4[0xf7] = '\0';
      FUN_080076fc();
    }
    else {
      pcVar4[0xf0] = '\x02';
      pcVar4[0xf1] = '\0';
      pcVar4[0xf2] = '\0';
      pcVar4[0xf3] = '\0';
      pcVar4[0xf4] = '\x0f';
      pcVar4[0xf5] = '\0';
      pcVar4[0xf6] = '\0';
      pcVar4[0xf7] = '\0';
      FUN_08003e40();
    }
  }
  else if (cVar1 == '\x05') {
    DAT_080053d4[8] = '\x06';
  }
  puVar9 = DAT_08005418;
  pcVar5 = DAT_080053d4;
  if (*DAT_080053d8 != 0) {
    return;
  }
  cVar1 = *pcVar4;
  if (cVar1 == '\x01') {
    *pcVar4 = '\0';
    *puVar9 = 0;
    pcVar3[0x10] = '\0';
    pcVar3[0x11] = '\0';
    pcVar3[0x12] = '\0';
    pcVar3[0x13] = '\0';
  }
  else if (cVar1 == '\x03') {
    *pcVar4 = '\x04';
    if (*(int *)(pcVar5 + 0xf0) == 2) {
      pcVar5[0xf0] = '\0';
      pcVar5[0xf1] = '\0';
      pcVar5[0xf2] = '\0';
      pcVar5[0xf3] = '\0';
      pcVar5[0xf4] = '\0';
      pcVar5[0xf5] = '\0';
      pcVar5[0xf6] = '\0';
      pcVar5[0xf7] = '\0';
      FUN_080076fc();
    }
    else {
      pcVar5[0xf0] = '\x01';
      pcVar5[0xf1] = '\0';
      pcVar5[0xf2] = '\0';
      pcVar5[0xf3] = '\0';
      pcVar5[0xf4] = '\x0f';
      pcVar5[0xf5] = '\0';
      pcVar5[0xf6] = '\0';
      pcVar5[0xf7] = '\0';
      FUN_08003e40();
    }
  }
  else if (cVar1 == '\x05') {
    *pcVar4 = '\x06';
  }
  pbVar10 = DAT_0800541c;
  cVar1 = pcVar4[0x10];
  if (cVar1 == '\x01') {
    pcVar4[0x10] = '\0';
    pcVar3[0x1c] = '\0';
    pcVar3[0x1d] = '\0';
    pcVar3[0x1e] = '\0';
    pcVar3[0x1f] = '\0';
  }
  else if (cVar1 == '\x03') {
    pcVar4[0x10] = '\x04';
    puVar8 = DAT_080053f4;
    bVar15 = *pbVar10;
    if (bVar15 == 0) {
      if (*DAT_08005420 != 0) goto LAB_0800522c;
    }
    else {
      if (bVar15 == 1) {
        *DAT_08005434 = (uint)(*(byte *)(DAT_0800542c + (uint)*DAT_08005430) >> 4);
      }
      else if (bVar15 != 2) {
        if ((bVar15 == 3) && (*DAT_08005420 == 0)) {
          *pcVar3 = '\x01';
          puVar9 = DAT_080053f8;
          *puVar8 = 0;
          pcVar3[0x24] = '\0';
          piVar14 = DAT_08005424;
          pcVar3[0x25] = '\0';
          pcVar3[0x26] = '\0';
          pcVar3[0x27] = '\0';
          pcVar3[2] = '\0';
          *puVar6 = 2;
          *piVar14 = 0;
          *DAT_08005428 = 0;
          *puVar9 = 8;
          FUN_080041a8();
          FUN_08002f00();
          *puVar7 = *puVar7 & 0xffffff9f;
        }
        goto LAB_0800522e;
      }
LAB_0800522c:
      pcVar3[0x1c] = '\x01';
      pcVar3[0x1d] = '\0';
      pcVar3[0x1e] = '\0';
      pcVar3[0x1f] = '\0';
    }
LAB_0800522e:
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    pcVar4[0x10] = '\x06';
  }
  piVar14 = DAT_0800543c;
  puVar9 = DAT_08005438;
  cVar1 = pcVar4[0x18];
  if (cVar1 == '\x01') {
    pcVar4[0x18] = '\0';
    pcVar3[0x14] = '\0';
    pcVar3[0x15] = '\0';
    pcVar3[0x16] = '\0';
    pcVar3[0x17] = '\0';
    *puVar9 = 0;
    puVar9 = DAT_080053fc;
    if (*(int *)(pcVar3 + 4) == 0) {
      if ((*DAT_0800541c == 3) && (*DAT_08005424 == 0 && *DAT_08005420 == 0)) {
        *pcVar3 = '\0';
        *puVar6 = 2;
        *puVar9 = 0;
        FUN_08002f00();
        *puVar7 = *puVar7 & 0xfffffcff;
      }
      piVar14 = DAT_0800543c;
      if (*DAT_0800543c != 0) {
        *(char *)(iVar13 + 0x32) = (char)*DAT_0800543c;
        *(undefined2 *)(iVar13 + 0x36) = 0xffff;
        *DAT_08005440 = 1;
        *piVar14 = 0;
      }
      *puVar7 = *puVar7 & 0xfffffc7f;
    }
    else {
      pcVar3[4] = '\0';
      pcVar3[5] = '\0';
      pcVar3[6] = '\0';
      pcVar3[7] = '\0';
    }
  }
  else if (cVar1 == '\x03') {
    pcVar4[0x18] = '\x04';
    pcVar3[0x14] = '\x01';
    pcVar3[0x15] = '\0';
    pcVar3[0x16] = '\0';
    pcVar3[0x17] = '\0';
    *piVar14 = 0;
    if (*DAT_0800541c < 2) {
      *DAT_08005444 = 0;
      *DAT_08005448 = 0;
      *puVar9 = 1;
    }
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    pcVar4[0x18] = '\x06';
  }
  pbVar10 = DAT_0800541c;
  cVar1 = pcVar4[0xa0];
  if (cVar1 == '\x01') {
    pcVar4[0xa0] = '\0';
  }
  else if (cVar1 == '\x03') {
    pcVar4[0xa0] = '\x04';
    puVar8 = DAT_080053f0;
    if (((*pbVar10 == 3) && (*DAT_08005424 == 0)) && (*DAT_08005420 == 0)) {
      *pcVar3 = '\x02';
      puVar9 = DAT_08005428;
      *puVar8 = 0;
      *DAT_080053ec = '\x02';
      *puVar9 = 0;
      FUN_08002f00();
      uVar16 = *puVar7;
      uVar11 = uVar16 & 0xfffffc9f;
      *puVar7 = uVar11;
      if ((int)(uVar11 << 0x18) < 0) {
        *puVar7 = uVar16 & 0xfffffc1f;
      }
    }
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    pcVar4[0xa0] = '\x06';
  }
  cVar1 = DAT_080053d4[0x88];
  if (cVar1 == '\x01') {
    DAT_080053d4[0x88] = '\0';
    if (*(int *)(pcVar3 + 0x18) == 0) {
      uVar16 = *puVar7;
      *puVar7 = uVar16 & 0xfffffdff;
      if (*pcVar3 == '\x01') {
        if (pcVar3[2] == '\x01') {
          *puVar6 = 1;
          *puVar7 = uVar16 & 0xfffffdff | 0x200;
        }
        else {
          *puVar6 = 2;
        }
      }
    }
    FUN_08004d10(9);
  }
  else if (cVar1 == '\x03') {
    DAT_080053d4[0x88] = '\x04';
    puVar8 = DAT_08005860;
    pcVar4 = DAT_0800585c;
    if (*DAT_0800541c == 3) {
      if (*pcVar3 == '\x01') {
        if (*(int *)(pcVar3 + 0x18) == 0) {
          *puVar7 = *puVar7 | 0x200;
          *puVar6 = 1;
          if (*(int *)(pcVar3 + 0x14) == 0) {
            pcVar3[2] = '\0';
          }
          else {
            pcVar3[2] = '\x01';
            pcVar3[4] = '\x01';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
          }
        }
        else {
          bVar15 = *(byte *)(iVar13 + *DAT_080053f4 + 1);
          bVar17 = bVar15 & 0x7f;
          if ((int)((uint)bVar15 << 0x18) < 0) {
            if ((bVar17 == 0x18) || (bVar17 != 0x24)) {
              bVar15 = 0x24;
            }
            else {
              bVar15 = 0x18;
            }
            bVar15 = bVar15 | 0x80;
          }
          else if (bVar17 < 0x18) {
            bVar15 = bVar15 + 0xc;
          }
          else {
            bVar15 = bVar15 - 0xc;
          }
          *(byte *)(iVar13 + *DAT_080053f4 + 1) = bVar15;
          FUN_08006ddc(bVar15);
          *DAT_08005858 = 1;
        }
      }
      else if (*pcVar3 == '\x02') {
        if (*DAT_0800585c != '\x01') {
          *DAT_0800585c = '\0';
          uVar16 = *puVar8;
          uVar2 = (ushort)(1 << (uVar16 & 0xff));
          *(ushort *)(iVar13 + 0x34) = *(ushort *)(iVar13 + 0x34) | uVar2;
          uVar16 = uVar16 + 1;
          *(ushort *)(iVar13 + 0x36) = *(ushort *)(iVar13 + 0x36) & ~uVar2;
          *puVar8 = uVar16;
          puVar9 = DAT_08005864;
          if (*(byte *)(iVar13 + 0x32) == uVar16) {
            *pcVar3 = '\0';
            *puVar6 = 2;
            *puVar9 = 0;
            *pcVar4 = '\x02';
          }
          *DAT_08005858 = 1;
          *puVar7 = *puVar7 | 0x200;
        }
      }
      else if (*(int *)(pcVar3 + 0x14) != 0) {
        if (*(char *)(iVar13 + 0x31) == '\0') {
          uVar16 = 0x10;
        }
        else {
          uVar16 = 0xf;
        }
        if (*DAT_08005868 < uVar16) {
          *DAT_08005868 = *DAT_08005868 + 1;
        }
      }
    }
    if (*(int *)(DAT_0800586c + 0x34) != 0) {
      FUN_08003e40();
    }
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(DAT_08005870 + 0x88) = 6;
  }
  cVar1 = *(char *)(DAT_08005870 + 0x90);
  if (cVar1 == '\x01') {
    *(undefined1 *)(DAT_08005870 + 0x90) = 0;
    if (*(int *)(pcVar3 + 0x18) == 0) {
      uVar16 = *puVar7;
      *puVar7 = uVar16 & 0xfffffeff;
      if (*pcVar3 == '\x01') {
        if (pcVar3[2] == '\x02') {
          *puVar6 = 3;
          *puVar7 = uVar16 & 0xfffffeff | 0x100;
        }
        else {
          *puVar6 = 2;
        }
      }
    }
    FUN_08004d10(0);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(DAT_08005870 + 0x90) = 4;
    puVar8 = DAT_08005860;
    pcVar4 = DAT_0800585c;
    if (*DAT_08005874 == '\x03') {
      if (*pcVar3 == '\x01') {
        if (*(int *)(pcVar3 + 0x18) == 0) {
          *puVar7 = *puVar7 | 0x100;
          *puVar6 = 3;
          if (*(int *)(pcVar3 + 0x14) == 0) {
            pcVar3[2] = '\0';
          }
          else {
            pcVar3[2] = '\x02';
            pcVar3[4] = '\x01';
            pcVar3[5] = '\0';
            pcVar3[6] = '\0';
            pcVar3[7] = '\0';
          }
        }
        else {
          bVar15 = *(byte *)(iVar13 + *DAT_08005878 + 1);
          bVar17 = bVar15 & 0x7f;
          if ((int)((uint)bVar15 << 0x18) < 0) {
            if ((bVar17 == 0x18) || (bVar17 != 0x24)) {
              bVar15 = 0x24;
            }
            else {
              bVar15 = 0x30;
            }
            bVar15 = bVar15 | 0x80;
          }
          else if (bVar17 < 0x24) {
            bVar15 = bVar15 + 0xc;
          }
          else {
            bVar15 = bVar15 - 0xc;
          }
          *(byte *)(iVar13 + *DAT_08005878 + 1) = bVar15;
          FUN_08006ddc(bVar15);
LAB_0800564c:
          *DAT_08005858 = 1;
        }
      }
      else if (*pcVar3 == '\x02') {
        if (*DAT_0800585c != '\x01') {
          *DAT_0800585c = '\0';
          uVar16 = *puVar8;
          if (uVar16 == 0) {
            *(ushort *)(iVar13 + 0x34) = *(ushort *)(iVar13 + 0x34) | 1;
          }
          else {
            *(ushort *)(iVar13 + 0x34) =
                 *(ushort *)(iVar13 + 0x34) & ~(ushort)(1 << (uVar16 & 0xff));
          }
          *(ushort *)(iVar13 + 0x36) = *(ushort *)(iVar13 + 0x36) & ~(ushort)(1 << (uVar16 & 0xff));
          *puVar8 = uVar16 + 1;
          puVar9 = DAT_08005864;
          if ((uint)*(byte *)(iVar13 + 0x32) == uVar16 + 1) {
            *pcVar3 = '\0';
            *puVar6 = 2;
            *puVar9 = 0;
            *pcVar4 = '\x02';
          }
          *DAT_08005858 = 1;
          *puVar7 = *puVar7 | 0x100;
        }
      }
      else if ((*(int *)(pcVar3 + 0x14) != 0) && (*DAT_08005868 == 0)) {
        *(undefined1 *)(iVar13 + 0x32) = 0xc;
        *(undefined1 *)(iVar13 + 0x31) = 1;
        goto LAB_0800564c;
      }
    }
    if (*(int *)(DAT_0800586c + 0x34) != 0) {
      FUN_08003e40();
    }
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(DAT_08005870 + 0x90) = 6;
  }
  cVar1 = *(char *)(DAT_08005870 + 0x98);
  if (cVar1 == '\x01') {
    *(undefined1 *)(DAT_08005870 + 0x98) = 0;
    if (*pcVar3 == '\x01') {
      if (*(int *)(pcVar3 + 0x18) != 0) {
        *DAT_0800587c = 8;
      }
    }
    else if (*pcVar3 == '\x02') {
      *puVar7 = *puVar7 & 0xffffffbf;
    }
    FUN_08004d10(100);
    goto LAB_08005764;
  }
  if (cVar1 != '\x03') {
    if (cVar1 == '\x05') {
      *(undefined1 *)(DAT_08005870 + 0x98) = 6;
    }
    goto LAB_08005764;
  }
  *(undefined1 *)(DAT_08005870 + 0x98) = 4;
  puVar8 = DAT_08005860;
  pcVar4 = DAT_0800585c;
  if (*DAT_08005880 != 0) {
    *DAT_08005884 = 1;
    goto LAB_08005764;
  }
  if ((*DAT_08005888 == 0 && *DAT_08005874 == '\0') || (*DAT_08005874 == '\x01')) goto LAB_08005764;
  cVar1 = *pcVar3;
  if (cVar1 == '\0') {
    FUN_08005e28(0);
LAB_0800574e:
    *puVar7 = *puVar7 | 0x40;
  }
  else if (cVar1 == '\x01') {
    if (*(int *)(pcVar3 + 0x18) != 0) {
      iVar12 = *DAT_08005878 + iVar13;
      if (*(char *)(iVar12 + 0x11) == '\0') {
        *(undefined1 *)(iVar12 + 0x11) = 1;
        uVar16 = *puVar7 | 0x40;
      }
      else {
        *(undefined1 *)(iVar12 + 0x11) = 0;
        uVar16 = *puVar7 & 0xffffffbf;
      }
      *puVar7 = uVar16;
      *DAT_08005858 = 1;
    }
  }
  else if ((cVar1 == '\x02') && (*DAT_0800585c != '\x01')) {
    *DAT_0800585c = '\0';
    uVar16 = *puVar8;
    *(ushort *)(iVar13 + 0x36) = *(ushort *)(iVar13 + 0x36) | (ushort)(1 << (uVar16 & 0xff));
    uVar16 = uVar16 + 1;
    *puVar8 = uVar16;
    puVar9 = DAT_08005864;
    if (*(byte *)(iVar13 + 0x32) == uVar16) {
      *pcVar3 = '\0';
      *puVar6 = 2;
      *puVar9 = 0;
      *pcVar4 = '\x02';
    }
    *DAT_08005858 = 1;
    goto LAB_0800574e;
  }
  FUN_08003e40();
LAB_08005764:
  piVar14 = DAT_08005880;
  iVar12 = DAT_08005870;
  cVar1 = *(char *)(DAT_08005870 + 0xa8);
  if (cVar1 == '\x01') {
    *(undefined1 *)(DAT_08005870 + 0xa8) = 0;
    FUN_08004d10(200);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(DAT_08005870 + 0xa8) = 4;
    if (*piVar14 == 0) {
      if ((*DAT_08005888 != 0 || *DAT_08005874 != '\0') && (*DAT_08005874 != '\x01')) {
        if (*pcVar3 == '\0') {
          FUN_08005e28(1);
          *puVar7 = *puVar7 | 0x20;
        }
        else if ((*pcVar3 == '\x01') && (*(int *)(pcVar3 + 0x18) != 0)) {
          iVar13 = iVar13 + *DAT_08005878;
          if (*(char *)(iVar13 + 0x21) == '\0') {
            *(undefined1 *)(iVar13 + 0x21) = 1;
            uVar16 = *puVar7 | 0x20;
          }
          else {
            *(undefined1 *)(iVar13 + 0x21) = 0;
            uVar16 = *puVar7 & 0xffffffdf;
          }
          *puVar7 = uVar16;
          *DAT_08005858 = 1;
        }
        FUN_08003e40();
      }
    }
    else {
      *DAT_08005884 = 0;
    }
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(DAT_08005870 + 0xa8) = 6;
  }
  puVar6 = DAT_0800588c;
  cVar1 = *(char *)(iVar12 + 0xb0);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0xb0) = 0;
    *puVar6 = 0;
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0xb0) = 4;
    iVar13 = DAT_08005870;
    piVar14 = (int *)(DAT_08005870 + 0xe8);
    if (*piVar14 == 2) {
      *piVar14 = 0;
      *(undefined4 *)(iVar13 + 0xec) = 0;
      FUN_08003dbc();
    }
    else {
      *piVar14 = 1;
      *(undefined4 *)(iVar13 + 0xec) = 0xf;
      FUN_08003e40();
    }
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0xb0) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x20);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x20) = 0;
    FUN_08004ed0(1);
    FUN_08005ed8(0);
    FUN_08004d10(1);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x20) = 4;
    FUN_08004e44(1);
    FUN_08005e74(0);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x20) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x28);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x28) = 0;
    FUN_08004ed0(2);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x28) = 4;
    FUN_08004e44(2);
    FUN_080034e8();
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x28) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x30);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x30) = 0;
    FUN_08004ed0(3);
    FUN_08005ed8(1);
    FUN_08004d10(2);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x30) = 4;
    FUN_08004e44(3);
    FUN_08005e74(1);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x30) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x38);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x38) = 0;
    FUN_08004ed0(4);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x38) = 4;
    FUN_08004e44();
    FUN_08004bac();
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x38) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x40);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x40) = 0;
    FUN_08004ed0(5);
    FUN_08005ed8(2);
    FUN_08004d10(3);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x40) = 4;
    FUN_08004e44(5);
    FUN_08005e74(2);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x40) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x48);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x48) = 0;
    FUN_08004ed0(6);
    FUN_08005ed8(3);
    FUN_08004d10(4);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x48) = 4;
    FUN_08004e44(6);
    FUN_08005e74(3);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x48) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x50);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x50) = 0;
    FUN_08004ed0(7);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x50) = 4;
    FUN_08004e44(7);
    FUN_08003e40();
    FUN_0800611c();
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x50) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x58);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x58) = 0;
    FUN_08004ed0(8);
    FUN_08005ed8(4);
    FUN_08004d10(5);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x58) = 4;
    FUN_08004e44(8);
    FUN_08005e74(4);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x58) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x60);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x60) = 0;
    FUN_08004ed0(9);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x60) = 4;
    FUN_08004e44(9);
    FUN_08003060();
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x60) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x68);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x68) = 0;
    FUN_08004ed0(10);
    FUN_08005ed8(5);
    FUN_08004d10(6);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x68) = 4;
    FUN_08004e44(10);
    FUN_08005e74(5);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x68) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x70);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x70) = 0;
    FUN_08004ed0(0xb);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x70) = 4;
    FUN_08004e44(0xb);
    FUN_08006e08();
    FUN_08003e40();
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x70) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x78);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x78) = 0;
    FUN_08004ed0(0xc);
    FUN_08005ed8(6);
    FUN_08004d10(7);
  }
  else if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x78) = 4;
    FUN_08004e44(0xc);
    FUN_08005e74(6);
  }
  else if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x78) = 6;
  }
  cVar1 = *(char *)(iVar12 + 0x80);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar12 + 0x80) = 0;
    FUN_08004ed0(0xd);
    FUN_08005ed8(7);
    FUN_08004d10(8);
    return;
  }
  if (cVar1 == '\x03') {
    *(undefined1 *)(iVar12 + 0x80) = 4;
    FUN_08004e44(0xd);
    FUN_08005e74(7);
    return;
  }
  if (cVar1 == '\x05') {
    *(undefined1 *)(iVar12 + 0x80) = 6;
    return;
  }
  return;
}


