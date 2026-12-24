// 08007a90 FUN_08007a90

void FUN_08007a90(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  
  piVar3 = DAT_08007b34;
  iVar2 = DAT_08007b30;
  piVar1 = DAT_08007b20;
  if (*DAT_08007b20 == 0) {
    puVar6 = DAT_08007b28;
  }
  else {
    puVar6 = DAT_08007b24;
  }
  if (*DAT_08007b2c == '\0') {
    *(undefined4 *)(DAT_08007b30 + param_1 * 4) = 1;
    if (*piVar3 == 0) {
      puVar6[2] = param_1;
      puVar6[3] = param_1;
      *puVar6 = 1;
      puVar6[1] = param_1;
      if (*piVar1 == 0) {
        *DAT_08007b24 = 0;
      }
    }
    else {
      uVar4 = 0;
      *puVar6 = 1;
      do {
        if (*(int *)(iVar2 + uVar4 * 4) == 1) {
          puVar6[2] = uVar4;
          puVar6[1] = uVar4;
          break;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < 8);
      iVar5 = 7;
      do {
        if (*(int *)(iVar2 + iVar5 * 4) == 1) {
          puVar6[3] = iVar5;
          break;
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    iVar2 = DAT_08007b38;
    *piVar3 = 1;
    *(undefined4 *)(iVar2 + 0xc) = 0;
    if (*piVar1 == 0) {
      FUN_08003920();
      *DAT_08007b48 = 0;
      *DAT_08007b4c = 1;
    }
    else if (*DAT_08007b3c == '\0') {
      *DAT_08007b40 = 1;
      *DAT_08007b44 = 0;
    }
  }
  return;
}


