// 08009b00 FUN_08009b00

void FUN_08009b00(uint param_1)

{
  char *pcVar1;
  char cVar2;
  byte bVar3;
  uint uVar4;
  undefined4 uVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  undefined4 local_28;
  uint local_20;
  
  pcVar1 = DAT_08009d7c;
  puVar6 = &local_20;
  local_20._0_1_ = (char)param_1;
  uVar4 = param_1 & 0xff;
  cVar2 = *DAT_08009d7c;
  uVar7 = *(uint *)(DAT_08009d7c + 0x14);
  pcVar9 = DAT_08009d7c + 0x28;
  local_20 = param_1;
  if ((int)(param_1 << 0x18) < 0) {
    if (uVar4 == 0xf0) {
      *DAT_08009d7c = '\x01';
LAB_08009b3c:
      pcVar1[0x14] = '\0';
      pcVar1[0x15] = '\0';
      pcVar1[0x16] = '\0';
      pcVar1[0x17] = '\0';
      uVar5 = FUN_080042cc();
      *(undefined4 *)(pcVar1 + 0x18) = uVar5;
      iVar8 = *(int *)(pcVar1 + 0x14);
      pcVar9[iVar8] = (char)uVar5;
      pcVar9[iVar8 + 1] = (char)local_20;
      *(int *)(pcVar1 + 0x14) = iVar8 + 2;
      uVar4 = local_20 & 0xf0;
      if (uVar4 < 0xf0) {
        if (uVar4 != 0xb0) {
          if (uVar4 < 0xb1) {
            if (((uVar4 != 0x80) && (uVar4 != 0x90)) && (uVar4 != 0xa0)) {
switchD_08009c1c_default:
              bVar3 = 4;
              goto LAB_08009c3e;
            }
          }
          else {
            if ((uVar4 == 0xc0) || (uVar4 == 0xd0)) goto switchD_08009c1c_caseD_f1;
            if (uVar4 != 0xe0) goto switchD_08009c1c_default;
          }
        }
switchD_08009c1c_caseD_f0:
        bVar3 = 2;
      }
      else {
        switch(local_20 & 0xff) {
        case 0xf0:
        case 0xf2:
          goto switchD_08009c1c_caseD_f0;
        case 0xf1:
        case 0xf3:
switchD_08009c1c_caseD_f1:
          bVar3 = 1;
          break;
        case 0xf4:
        case 0xf5:
        case 0xf6:
        case 0xf7:
        case 0xf8:
        case 0xf9:
        case 0xfa:
        case 0xfb:
        case 0xfc:
        case 0xfd:
        case 0xfe:
        case 0xff:
          bVar3 = 0;
          break;
        default:
          goto switchD_08009c1c_default;
        }
      }
LAB_08009c3e:
      pcVar1[0x2c] = bVar3 + 2;
      if (bVar3 != 0) {
        if (bVar3 < 3) goto LAB_08009c48;
        goto LAB_08009bae;
      }
      FUN_080099c0(DAT_08009d7c + 0x28,4);
      uVar5 = 1;
      goto LAB_08009d4e;
    }
    if (uVar4 != 0xf7) {
      if ((0xf0 < uVar4) && (0xf3 < uVar4)) {
        if (uVar4 < 0xf8) {
          return;
        }
        cVar2 = FUN_080042cc();
        pcVar9 = DAT_08009d7c;
        DAT_08009d7c[0x20] = cVar2;
        pcVar9[0x21] = (char)local_20;
        local_28 = CONCAT13(pcVar9[0x23],CONCAT12(pcVar9[0x22],CONCAT11(pcVar9[0x21],pcVar1[0x20])))
        ;
        FUN_080061f0(local_28,pcVar9[0x24],1);
        FUN_080099c0(DAT_08009d7c + 0x20,4);
        FUN_08006854(puVar6,1);
        return;
      }
      *DAT_08009d7c = '\x02';
      goto LAB_08009b3c;
    }
    if (cVar2 == '\x01') {
      *pcVar9 = (char)uVar7 + '\x04';
      pcVar9[uVar7] = (char)local_20;
      while (uVar7 = uVar7 + 1, uVar7 < 4) {
        pcVar9[uVar7] = '\0';
      }
      FUN_080061f0(*(undefined4 *)(pcVar1 + 0x28),pcVar1[0x2c],1);
    }
  }
  else {
    uVar4 = *(int *)(DAT_08009d7c + 0x14) + 1;
    if (cVar2 == '\x01') {
      pcVar9[uVar7] = (char)local_20;
      *(uint *)(pcVar1 + 0x14) = uVar4;
      if (uVar4 < (byte)pcVar1[0x2c]) {
        return;
      }
      pcVar1[0x14] = '\x01';
      pcVar1[0x15] = '\0';
      pcVar1[0x16] = '\0';
      pcVar1[0x17] = '\0';
      FUN_080061f0(*(undefined4 *)(pcVar1 + 0x28),pcVar1[0x2c],1);
      return;
    }
    if (cVar2 == '\x02') {
      pcVar9[uVar7] = (char)local_20;
      *(uint *)(pcVar1 + 0x14) = uVar4;
      if (uVar4 < (byte)pcVar1[0x2c]) {
        return;
      }
      FUN_080061f0(*(undefined4 *)(pcVar1 + 0x28),pcVar1[0x2c],1);
      FUN_080099c0(DAT_08009d7c + 0x28,4);
      FUN_08006854(pcVar1 + 0x29,3);
      *pcVar1 = '\0';
      return;
    }
    iVar8 = *(int *)(DAT_08009d7c + 0x18);
    cVar2 = DAT_08009d7c[1];
    switch(iVar8) {
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xe:
      if (cVar2 == '\0') {
        *pcVar9 = (char)iVar8;
        pcVar1[0x29] = pcVar1[0x29] & 0xfU | (byte)(iVar8 << 4);
        pcVar1[0x2a] = (char)local_20;
        pcVar1[1] = '\x01';
        return;
      }
      if (cVar2 != '\x01') goto switchD_08009c7c_default;
      DAT_08009d7c[0x2b] = (char)local_20;
      break;
    case 0xc:
    case 0xd:
      *pcVar9 = (char)iVar8;
      pcVar1[0x29] = pcVar1[0x29] & 0xfU | (byte)(iVar8 << 4);
      pcVar1[0x2a] = (char)local_20;
      break;
    default:
switchD_08009c7c_default:
      if (cVar2 != '\x02') {
        return;
      }
      goto LAB_08009d16;
    }
    pcVar1[1] = '\x02';
LAB_08009d16:
    FUN_080061f0(*(undefined4 *)(pcVar1 + 0x28),pcVar1[0x2c],1);
    FUN_080099c0(DAT_08009d7c + 0x28,4);
    uVar5 = 3;
    puVar6 = (uint *)(pcVar1 + 0x29);
LAB_08009d4e:
    FUN_08006854(puVar6,uVar5);
  }
LAB_08009bae:
  *pcVar1 = '\0';
LAB_08009c48:
  pcVar1[1] = '\0';
  return;
}


