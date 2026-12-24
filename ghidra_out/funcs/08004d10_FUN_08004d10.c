// 08004d10 FUN_08004d10

void FUN_08004d10(uint param_1)

{
  int *piVar1;
  byte *pbVar2;
  int *piVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  
  *DAT_08004df8 = 0;
  piVar3 = DAT_08004e10;
  pbVar2 = DAT_08004e04;
  piVar1 = DAT_08004e00;
  if (*DAT_08004dfc == 0) {
    if (*DAT_08004e08 == 0) {
      return;
    }
    *DAT_08004e0c = 0xfa;
    piVar1 = DAT_08004e1c;
    if (*piVar3 == 0) {
      uVar4 = 8;
      piVar5 = DAT_08004e18;
    }
    else {
      uVar4 = 7;
      piVar5 = DAT_08004e14;
    }
    if (*DAT_08004e1c != 0) {
      if (param_1 < uVar4) {
        if (*piVar5 == 0) {
          *piVar5 = param_1 + 9;
          *piVar1 = 0;
        }
        goto LAB_08004dde;
      }
      *DAT_08004e1c = 0;
    }
    if (param_1 == 0) {
      return;
    }
    if (9 < param_1) {
      return;
    }
    *piVar5 = param_1 - 1;
    if (param_1 == 1) {
      *piVar1 = 1;
    }
LAB_08004dde:
    FUN_08003b06(*piVar3 + 0x3081,piVar5,1);
    FUN_08009e94();
    return;
  }
  iVar6 = *DAT_08004e00;
  if (iVar6 == 0) {
    if (param_1 == 0) {
      return;
    }
    *DAT_08004e04 = (byte)(param_1 - 1);
    if (param_1 < 100) {
      *piVar1 = 1;
      return;
    }
    iVar6 = 2;
LAB_08004d72:
    *piVar1 = iVar6;
  }
  else {
    uVar4 = (uint)*DAT_08004e04;
    if (iVar6 == 1) {
      param_1 = (param_1 + (uVar4 + 1) * 10) - 1;
    }
    else {
      if (iVar6 == 2) {
        *DAT_08004e04 = (char)param_1 + *DAT_08004e04;
        iVar6 = 3;
        goto LAB_08004d72;
      }
      if (iVar6 != 3) {
        return;
      }
      iVar6 = uVar4 % 100 + 1;
      uVar4 = uVar4 - iVar6;
      *DAT_08004e04 = (byte)uVar4;
      param_1 = param_1 + (uVar4 & 0xff) + iVar6 * 10;
      if (0xf9 < param_1) {
        param_1 = 0xf9;
      }
    }
    *pbVar2 = (byte)param_1;
    *piVar1 = 100;
  }
  return;
}


