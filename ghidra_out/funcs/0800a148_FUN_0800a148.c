// 0800a148 FUN_0800a148

void FUN_0800a148(int param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  char *pcVar5;
  undefined4 *puVar6;
  int *piVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  undefined4 *puVar13;
  uint uVar14;
  uint uVar15;
  byte *pbVar16;
  undefined4 uVar17;
  char *pcVar18;
  byte *pbVar19;
  bool bVar20;
  bool bVar21;
  undefined4 local_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  undefined1 local_a8 [7];
  undefined1 local_a1;
  byte local_a0;
  byte local_9f;
  byte local_9e [114];
  undefined1 local_2c;
  undefined1 local_2b;
  undefined1 local_2a;
  
  iVar1 = DAT_0800a548;
  puVar6 = DAT_0800a544;
  if ((param_2 == 0) && (*(char *)(*(int *)(DAT_0800a540 + 4) + DAT_0800a540 + 0xb) != -9)) {
    return;
  }
  bVar2 = *(byte *)(param_1 + 7);
  pcVar18 = (char *)0x1;
  if (bVar2 == 0x7a) {
LAB_0800a1ca:
    uVar14 = 0;
    do {
      if (*(char *)(param_1 + uVar14) != *(char *)(DAT_0800a548 + uVar14)) {
        return;
      }
      uVar14 = uVar14 + 1;
    } while (uVar14 < 4);
  }
  else {
    if (bVar2 < 0x7b) {
      if (bVar2 != 3) {
        if (bVar2 == 0x70) {
          uVar14 = 0;
          do {
            if (*(char *)(param_1 + uVar14) != *(char *)(DAT_0800a548 + uVar14)) {
              *DAT_0800a54c = 0;
              return;
            }
            uVar14 = uVar14 + 1;
          } while (uVar14 < 4);
          FUN_08003c98();
          *puVar6 = 1;
          goto LAB_0800a1e6;
        }
        if (bVar2 != 0x79) goto LAB_0800a18e;
      }
      goto LAB_0800a1ca;
    }
    if ((bVar2 == 0x7b) || (bVar2 == 0x7c)) goto LAB_0800a1ca;
LAB_0800a18e:
    uVar14 = 0;
    do {
      if (*(char *)(param_1 + uVar14) != *(char *)(DAT_0800a548 + uVar14)) goto LAB_0800a19c;
      uVar14 = uVar14 + 1;
    } while (uVar14 < 7);
  }
LAB_0800a1e6:
  puVar13 = DAT_0800aa10;
  piVar12 = DAT_0800aa0c;
  piVar11 = DAT_0800a9fc;
  iVar10 = DAT_0800a9e8;
  puVar9 = DAT_0800a9b4;
  iVar8 = DAT_0800a558;
  pcVar5 = DAT_0800a554;
  piVar7 = DAT_0800a550;
  bVar2 = *(byte *)(param_1 + 7);
  if (bVar2 == 0x1b) {
    pbVar19 = (byte *)(param_1 + 8);
    bVar2 = *pbVar19;
    bVar20 = 2 < bVar2;
    bVar21 = bVar2 == 3;
    if (bVar2 < 4) {
      FUN_0800a000(0,param_2);
      iVar1 = DAT_0800a9d4;
      if (*(byte *)(DAT_0800a9d4 + 0x44) != *pbVar19) {
        if (*piVar7 != 0) {
          FUN_080081ac(0);
        }
        *(byte *)(iVar1 + 0x44) = *pbVar19;
        FUN_08003b06(0x308b,pbVar19,1);
      }
      if (*(char *)(iVar1 + 0x44) == '\0') {
        FUN_08008a88();
        return;
      }
      FUN_0800befc(DAT_0800a9d8);
      *DAT_0800a9dc = 1;
      return;
    }
    goto LAB_0800a642;
  }
  if (0x1b < bVar2) {
    if (bVar2 == 0x78) {
      if (param_2 == 0) {
        bVar21 = 3 < *(byte *)(param_1 + 8);
        pbVar19 = (byte *)(param_1 + 8);
        if (!bVar21) {
          pbVar19 = (byte *)(param_1 + 9);
          uVar14 = (uint)*pbVar19;
          bVar21 = 0xf < uVar14;
          if (!bVar21) {
            bVar2 = *(byte *)(param_1 + 8);
            bVar21 = 7 < uVar14;
            if (bVar21) {
              uVar14 = uVar14 - 8;
            }
            uVar15 = 0;
            do {
              bVar3 = pbVar19[1];
              *(byte *)(iVar10 + uVar15) = bVar3 << 4;
              pbVar19 = pbVar19 + 2;
              *(byte *)(iVar10 + uVar15) = bVar3 << 4 | *pbVar19;
              uVar15 = uVar15 + 1;
            } while (uVar15 < 0x38);
            FUN_08006f10(DAT_0800a9e8);
            FUN_08003a24((uint)bVar2,bVar21,uVar14);
            FUN_0800a000(0);
            iVar1 = DAT_0800a9f8;
            if (((*(uint *)(DAT_0800a9ec + 4) == (uint)bVar2) &&
                ((bool)*(char *)(DAT_0800a9f0 + 0x10) == bVar21)) &&
               (*(uint *)(DAT_0800a9f0 + 4) == uVar14)) {
              if (*piVar7 == 0) {
                uVar14 = 0;
                do {
                  *(undefined1 *)(iVar1 + uVar14) = *(undefined1 *)(iVar10 + uVar14);
                  uVar14 = uVar14 + 1;
                } while (uVar14 < 0x38);
              }
              else {
                *DAT_0800a9f4 = 0xffff;
              }
            }
            goto switchD_0800a94e_default;
          }
        }
LAB_0800a7d8:
        do {
          pbVar16 = pbVar19;
          if (bVar21) goto LAB_0800a5fc;
          pbVar19 = pbVar16 + 1;
          uVar14 = (uint)*pbVar19;
          bVar21 = true;
        } while (0xf < uVar14);
        bVar2 = *pbVar16;
        bVar21 = 7 < uVar14;
        if (bVar21) {
          uVar14 = uVar14 - 8;
        }
        FUN_08003994(bVar2,bVar21,uVar14);
        uVar14 = 0;
        do {
          local_a8[uVar14] = *(undefined1 *)(iVar1 + uVar14);
          uVar14 = uVar14 + 1;
        } while (uVar14 < 7);
        local_a1 = 0x78;
        local_9f = *pbVar19;
        uVar14 = 0;
        do {
          iVar1 = uVar14 * 2;
          bVar3 = *(byte *)(DAT_0800a9e8 + uVar14);
          uVar14 = uVar14 + 1;
          local_9e[iVar1] = bVar3 >> 4;
          local_9e[iVar1 + 1] = bVar3 & 0xf;
        } while (uVar14 < 0x38);
        local_9e[0x70] = 0xf7;
        local_a0 = bVar2;
        uVar17 = FUN_08006868(local_a8,&local_150,0x7b);
        FUN_080099c0(&local_150,uVar17);
      }
      goto switchD_0800a94e_default;
    }
    if (bVar2 < 0x79) {
      if (bVar2 == 0x5c) {
        bVar21 = param_2 == 1;
        do {
          if (!bVar21) {
            return;
          }
          bVar21 = *(char *)(param_1 + 8) == '\x01';
        } while (!bVar21);
        if (*DAT_0800a9fc == 0) {
          local_150 = DAT_0800aa00;
          uStack_14c = DAT_0800aa04;
          uStack_148 = DAT_0800aa08;
          FUN_08006644();
          FUN_08009dd4(&local_150,10);
          FUN_080034d8(1);
          FUN_08006834();
          *piVar11 = 0x32;
        }
        else {
          FUN_08006644();
          *piVar11 = 0;
        }
        goto switchD_0800a94e_default;
      }
      if (0x5c < bVar2) {
        if (bVar2 == 0x75) {
          FUN_08009e94();
        }
        else {
          if (bVar2 != 0x77) {
            return;
          }
          if (param_2 == 0) {
            bVar21 = 3 < *(byte *)(param_1 + 8);
            pbVar19 = (byte *)(param_1 + 8);
            goto LAB_0800a7d8;
          }
        }
        goto switchD_0800a94e_default;
      }
      if (bVar2 == 0x1c) {
        FUN_0800a000(0,param_2);
        if ((uint)*(byte *)(param_1 + 8) == *DAT_0800a9e0) {
          return;
        }
        *DAT_0800a9e0 = (uint)*(byte *)(param_1 + 8);
        uVar17 = 0x3089;
        goto LAB_0800a65c;
      }
      if (bVar2 != 0x50) {
        if (bVar2 != 0x58) {
          return;
        }
        FUN_08006e98();
        goto switchD_0800a94e_default;
      }
      cVar4 = *(char *)(param_1 + 8);
      if (cVar4 == '\x01') {
        FUN_08006644();
        *piVar12 = 1;
        FUN_08003d2c();
        uVar17 = 0xff;
        goto LAB_0800a978;
      }
      if (cVar4 == '\0') {
        FUN_08006644();
        *piVar12 = 0;
        goto switchD_0800a94e_default;
      }
      if (*DAT_0800aa0c == 0) goto switchD_0800a94e_default;
      *DAT_0800aa14 = 0x20;
      switch(*(char *)(param_1 + 8)) {
      case '\x02':
        uVar17 = 0x18;
        goto LAB_0800a978;
      case '\x03':
        uVar17 = 0x19;
LAB_0800a978:
        *puVar13 = uVar17;
        break;
      case '\x04':
        if (param_2 == 1) {
          FUN_08006644();
          local_2c = 0xa5;
          local_2b = 1;
          local_2a = 0;
          FUN_08009dd4(&local_2c,3);
          FUN_08006834();
        }
        break;
      case '\x05':
        if (param_2 == 1) {
          FUN_08006644();
        }
        break;
      case '\x06':
        FUN_08004200();
      }
      goto switchD_0800a94e_default;
    }
    switch(bVar2) {
    case 0x79:
      FUN_0800722c();
      if (*pcVar5 != '\0') {
        FUN_08006644();
        iVar1 = DAT_0800a560;
        *(undefined1 *)(DAT_0800a560 + 7) = 0x79;
        *(char *)(iVar1 + 8) = *(char *)(param_1 + 8);
        *(undefined1 *)(iVar1 + 9) = 0xf7;
        FUN_08009dd4(iVar1,10);
        FUN_080034d8(1);
      }
      cVar4 = *(char *)(param_1 + 8);
      if (cVar4 != '\x01') {
        bVar21 = cVar4 == '\0';
        pcVar18 = pcVar5;
        break;
      }
      FUN_08006834();
      goto LAB_0800a410;
    case 0x7a:
      FUN_0800722c();
      bVar21 = false;
      if (*pcVar5 == '\x01') {
        uVar14 = (uint)*(byte *)(param_1 + 8);
        if ((uVar14 == 0) || (0xf < uVar14)) {
          pcVar5[4] = '\x10';
          pcVar5[5] = '\0';
          pcVar5[6] = '\0';
          pcVar5[7] = '\0';
        }
        else {
          *(uint *)(pcVar5 + 4) = uVar14;
        }
        goto LAB_0800a3ae;
      }
      break;
    case 0x7b:
      bVar21 = false;
      if (*DAT_0800a554 == '\x02') {
        uVar14 = (uint)*(byte *)(param_1 + 8);
        if ((uVar14 == 0) || (0xf < uVar14)) {
          pcVar5[4] = '\x10';
          pcVar5[5] = '\0';
          pcVar5[6] = '\0';
          pcVar5[7] = '\0';
        }
        else {
          *(uint *)(DAT_0800a554 + 4) = uVar14;
        }
        if (*(byte *)(param_1 + 9) == 0) {
          pcVar5[0x10] = '\x01';
          pcVar5[0x11] = '\0';
          pcVar5[0x12] = '\0';
          pcVar5[0x13] = '\0';
        }
        else {
          *(uint *)(pcVar5 + 0x10) = (uint)*(byte *)(param_1 + 9);
        }
        bVar2 = *(byte *)(param_1 + 10);
        *(uint *)(pcVar5 + 8) = (uint)bVar2;
        uVar14 = *(uint *)(pcVar5 + 0x10);
        *(uint *)(pcVar5 + 0xc) = bVar2 / uVar14;
        iVar1 = DAT_0800a560;
        *(undefined1 *)(DAT_0800a560 + 7) = 0x7b;
        *(char *)(iVar1 + 8) = pcVar5[4];
        *(char *)(iVar1 + 9) = (char)uVar14;
        *(byte *)(iVar1 + 10) = bVar2 + 1;
        FUN_08009dd4(iVar1,0xc);
        *pcVar5 = '\x04';
        FUN_080071f0();
        FUN_08009afc(param_2);
        FUN_08007238();
        FUN_08006834();
        return;
      }
      break;
    case 0x7c:
      bVar21 = false;
      if (*DAT_0800a554 == '\x01') {
        cVar4 = *(char *)(param_1 + 8);
        DAT_0800a554[1] = cVar4;
        if (cVar4 == '\x01') {
LAB_0800a4ce:
          pcVar5[0x10] = '\x01';
          pcVar5[0x11] = '\0';
          pcVar5[0x12] = '\0';
          pcVar5[0x13] = '\0';
          *(undefined4 *)(pcVar5 + 0x18) = *(undefined4 *)(pcVar5 + 4);
        }
        else if (cVar4 != '\x02') {
          if (cVar4 == '\x03') {
            if (*(uint *)(pcVar5 + 4) < (uint)*(byte *)(param_1 + 9)) {
              *(uint *)(pcVar5 + 0x10) = *(uint *)(pcVar5 + 4);
            }
            else {
              *(uint *)(pcVar5 + 0x10) = (uint)*(byte *)(param_1 + 9);
            }
            pcVar5[0x18] = '\x01';
            pcVar5[0x19] = '\0';
            pcVar5[0x1a] = '\0';
            pcVar5[0x1b] = '\0';
            if (*(byte *)(param_1 + 10) < 3) {
              pcVar5[0x14] = *(byte *)(param_1 + 10);
            }
            else {
              pcVar5[0x14] = '\0';
            }
            *DAT_0800a568 = 0;
          }
          else {
            if (cVar4 != '\x04') {
              pcVar5[1] = '\x01';
              goto LAB_0800a4ce;
            }
            pcVar5[0x10] = '\x02';
            pcVar5[0x11] = '\0';
            pcVar5[0x12] = '\0';
            pcVar5[0x13] = '\0';
            *(int *)(pcVar5 + 0x18) = *(int *)(pcVar5 + 4);
            *(int *)(pcVar5 + 4) = *(int *)(pcVar5 + 4) << 1;
          }
        }
        FUN_0800a000(0,param_2);
        iVar1 = DAT_0800a560;
        pcVar5[0x20] = '\0';
        pcVar5[0x21] = '\0';
        pcVar5[0x22] = '\0';
        pcVar5[0x23] = '\0';
        pcVar5[0xc] = '\0';
        pcVar5[0xd] = '\0';
        pcVar5[0xe] = '\0';
        pcVar5[0xf] = '\0';
        *(undefined1 *)(iVar1 + 7) = 0x7b;
        *(char *)(iVar1 + 8) = pcVar5[4];
        *(char *)(iVar1 + 9) = pcVar5[0x10];
        *(undefined1 *)(iVar1 + 10) = 1;
        FUN_08009dd4(iVar1,0xc);
        if (*(int *)(pcVar5 + 0x18) == 0) {
          pcVar5[0x1c] = '\0';
          pcVar5[0x1d] = '\0';
          pcVar5[0x1e] = '\0';
          pcVar5[0x1f] = '\0';
        }
        else {
          pcVar5[0x1c] = '\x01';
          pcVar5[0x1d] = '\0';
          pcVar5[0x1e] = '\0';
          pcVar5[0x1f] = '\0';
          FUN_08003098();
        }
        *pcVar5 = '\x03';
        FUN_080071f0();
        FUN_08007238();
        FUN_080034d8(800);
        FUN_08007130(0xb0,0x7b,0);
        goto LAB_0800a58c;
      }
      break;
    case 0x7d:
      FUN_0800ac78();
      FUN_08007154();
      FUN_080071f0();
      if (*DAT_0800a9e4 == '\0') {
        uVar17 = 2;
      }
      else {
        uVar17 = 0;
      }
      FUN_080074f0(uVar17);
      goto switchD_0800a94e_default;
    case 0x7e:
      FUN_08009f40();
      goto switchD_0800a94e_default;
    default:
      goto switchD_0800a202_default;
    }
    if (!bVar21) goto LAB_0800a19c;
    if (*pcVar18 != '\0') {
      FUN_08006644();
    }
LAB_0800a410:
    uVar17 = 0;
    goto LAB_0800a414;
  }
  switch(bVar2) {
  case 2:
    if (*DAT_0800a554 == '\x03') {
      uVar17 = 0x20;
    }
    else if (*DAT_0800a554 == '\x04') {
      uVar17 = 0x21;
    }
    else {
      uVar17 = 0;
      if (*(int *)(DAT_0800a558 + 8) != 0) {
        uVar17 = 0x10;
      }
    }
    FUN_0800a110(uVar17);
    *(undefined4 *)(iVar8 + 0xc) = 0;
    break;
  case 3:
    bVar2 = *(byte *)(param_1 + 8);
    if (bVar2 == 0x20) {
      FUN_080074f0(*DAT_0800a55c != '\0');
      FUN_0800722c();
      FUN_08006cb0();
      *pcVar5 = '\x01';
      pcVar5[0x1c] = '\0';
      pcVar5[0x1d] = '\0';
      pcVar5[0x1e] = '\0';
      pcVar5[0x1f] = '\0';
      *(undefined4 *)(iVar8 + 8) = 0;
LAB_0800a3ae:
      FUN_0800a000(0,param_2);
LAB_0800a58c:
      FUN_08009afc(param_2);
      return;
    }
    if (0x20 < bVar2) {
      if (bVar2 == 0x21) {
        FUN_08006644();
        if (param_2 == 0) {
          FUN_08002e48();
        }
        FUN_080074f0(*DAT_0800a55c != '\0');
        FUN_0800722c();
        *pcVar5 = '\x02';
        pcVar5[0x1c] = '\0';
        iVar1 = DAT_0800a560;
        pcVar5[0x1d] = '\0';
        pcVar5[0x1e] = '\0';
        pcVar5[0x1f] = '\0';
        *(undefined4 *)(iVar8 + 8) = 0;
        *puVar6 = 0;
        *(undefined1 *)(iVar1 + 7) = 3;
        *(undefined1 *)(iVar1 + 8) = 0x21;
        *(undefined1 *)(iVar1 + 9) = 0xf7;
        FUN_08009dd4(iVar1,10);
        FUN_080041a8();
      }
      else {
        bVar21 = bVar2 == 0x30;
        if (!bVar21) goto LAB_0800a294;
        FUN_0800a000(0,param_2);
        *(undefined4 *)(DAT_0800a540 + 0xd4) = 2;
        *(undefined4 *)(iVar8 + 8) = 0;
LAB_0800a2c0:
        *puVar6 = 1;
      }
      goto LAB_0800a3ae;
    }
    if (bVar2 == 0) {
      if (*(int *)(DAT_0800a558 + 8) != 0) {
        *(undefined4 *)(DAT_0800a558 + 8) = 0;
      }
      if (*pcVar5 != '\0') {
        FUN_080034d8(1);
        FUN_08006644();
        if (param_2 == 0) {
          local_2c = 0xb0;
          local_2b = 0x7b;
          local_2a = 0;
          FUN_08009dd4(&local_2c,3);
        }
        else if (*pcVar5 == '\x04') {
          *puVar6 = 1;
        }
        FUN_08007238();
        FUN_080041a8();
        pcVar18 = DAT_0800a55c;
        *DAT_0800a564 = 0;
        *pcVar5 = '\0';
        pcVar5[0x1c] = '\0';
        pcVar5[0x1d] = '\0';
        pcVar5[0x1e] = '\0';
        pcVar5[0x1f] = '\0';
        if (*pcVar18 == '\0') {
          uVar17 = 2;
        }
        else {
          uVar17 = 0;
        }
        FUN_080074f0(uVar17);
        FUN_08006cb0();
        FUN_08003e54();
      }
      goto LAB_0800a3ae;
    }
    bVar21 = bVar2 == 0x10;
LAB_0800a294:
    if (bVar21) {
      FUN_0800ab54();
      FUN_0800a000(0,param_2);
      goto LAB_0800a2c0;
    }
    goto LAB_0800a19c;
  case 4:
    FUN_0800a074();
    break;
  case 5:
  case 7:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0x10:
  case 0x13:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
    return;
  case 6:
    FUN_0800a0c4();
    break;
  case 8:
    FUN_0800a03c();
    break;
  case 0xd:
    if (*(int *)(DAT_0800a558 + 8) != 0) {
      FUN_0800ab20(param_1 + 8);
      FUN_0800aba8();
    }
    break;
  case 0xe:
    pbVar19 = (byte *)(param_1 + 9);
    bVar21 = 0xf < *pbVar19;
    goto LAB_0800a5ac;
  case 0xf:
    pbVar19 = (byte *)(param_1 + 8);
    bVar21 = true;
    if (0x18 < *pbVar19) goto LAB_0800a5ac;
    FUN_0800a000(0,param_2);
    if (*piVar7 == 0) {
      FUN_080041a8();
    }
    *DAT_0800a9bc = *pbVar19;
    uVar17 = 0x3083;
    *DAT_0800a9c0 = 0;
    *DAT_0800a9c4 = 0;
    goto LAB_0800a65c;
  case 0x11:
    bVar20 = 0xb < *(byte *)(param_1 + 8);
    bVar21 = *(byte *)(param_1 + 8) == 0xc;
    goto LAB_0800a642;
  case 0x12:
    pbVar16 = (byte *)(param_1 + 8);
    if (2 < *pbVar16) goto LAB_0800a5fc;
    FUN_0800a000(0,param_2);
    *DAT_0800a9cc = *pbVar16;
    pcVar5[0x14] = *pbVar16;
    uVar17 = 0x3085;
    goto LAB_0800a686;
  case 0x14:
    pbVar19 = (byte *)(param_1 + 8);
    bVar21 = 2 < *pbVar19;
    if (!bVar21) {
      FUN_0800a000(0,param_2);
      FUN_08003b06(0x3087,pbVar19,1);
      *DAT_0800a9d0 = (uint)*pbVar19;
      return;
    }
LAB_0800a5ac:
    if (!bVar21) {
      if (*DAT_0800a550 != 0) {
        FUN_08007d68((char)*DAT_0800a9b4);
      }
      *puVar9 = (uint)*pbVar19;
      FUN_08002ec4();
      pbVar16 = pbVar19 + 1;
      if (*pbVar16 < 0x11) {
        FUN_08003b06(0x3082,pbVar19,1);
        FUN_0800a000(0,param_2);
        *DAT_0800a9b8 = (uint)*pbVar16;
        FUN_08002ec4();
        uVar17 = 0x3081;
LAB_0800a686:
        FUN_08003b06(uVar17,pbVar16,1);
      }
      else {
LAB_0800a5fc:
        FUN_0800a000(1,param_2);
      }
      break;
    }
    goto LAB_0800a19c;
  case 0x19:
    pbVar19 = (byte *)(param_1 + 8);
    bVar2 = *pbVar19;
    bVar20 = bVar2 != 0;
    bVar21 = bVar2 == 1;
    if (bVar2 < 2) {
      FUN_0800a000(0,param_2);
      iVar1 = DAT_0800a9d4;
      if (*(byte *)(DAT_0800a9d4 + 0x47) == *pbVar19) {
        return;
      }
      if (*piVar7 != 0) {
        FUN_080081ac(0);
      }
      *(byte *)(iVar1 + 0x47) = *pbVar19;
      FUN_08008eb8();
      uVar17 = 0x3088;
      goto LAB_0800a65c;
    }
    goto LAB_0800a642;
  case 0x1a:
    pbVar19 = (byte *)(param_1 + 8);
    bVar2 = *pbVar19;
    bVar20 = 2 < bVar2;
    bVar21 = bVar2 == 3;
    if (bVar2 < 4) {
      FUN_0800a000(0,param_2);
      iVar1 = DAT_0800a9d4;
      if (*(byte *)(DAT_0800a9d4 + 0x45) == *pbVar19) {
        return;
      }
      if (*piVar7 != 0) {
        FUN_080081ac(0);
      }
      *(byte *)(iVar1 + 0x45) = *pbVar19;
      uVar17 = 0x308a;
      goto LAB_0800a65c;
    }
LAB_0800a642:
    if (!bVar20 || bVar21) {
      FUN_0800a000(0,param_2);
      *DAT_0800a9c8 = *(undefined1 *)(param_1 + 8);
      uVar17 = 0x3084;
LAB_0800a65c:
      FUN_08003b06(uVar17,param_1 + 8,1);
    }
    else {
LAB_0800a19c:
      uVar17 = 1;
LAB_0800a414:
      FUN_0800a000(uVar17,param_2);
    }
  default:
    goto switchD_0800a202_default;
  }
switchD_0800a94e_default:
  *puVar6 = 1;
switchD_0800a202_default:
  return;
}


