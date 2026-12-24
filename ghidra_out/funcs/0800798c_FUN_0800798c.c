// 0800798c FUN_0800798c

void FUN_0800798c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  byte *pbVar8;
  int iVar9;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  piVar3 = DAT_08007a84;
  puVar2 = DAT_08007a80;
  iVar9 = DAT_08007a80[1];
  pbVar8 = (byte *)(DAT_08007a80 + -8);
  puVar7 = DAT_08007a80;
  if (*DAT_08007a84 != 0) {
    bVar1 = *pbVar8;
    if (bVar1 == 1) {
      puVar7 = &uStack_30;
    }
    else if (bVar1 == 0) {
      return;
    }
  }
  uStack_30 = param_3;
  uStack_2c = param_4;
  iVar4 = FUN_08002d60(DAT_08007a80[-5],1,0x1e);
  if (iVar4 == 0) {
    return;
  }
  uVar5 = puVar2[-5];
  if (uVar5 < 0x300) {
    FUN_08006f8c(3);
    *puVar7 = 6;
    puVar7[1] = 3;
  }
  else {
    if (uVar5 < 0x500) {
      FUN_08006f8c(2);
      uVar6 = 5;
    }
    else {
      if (0x6fe < uVar5) {
        if (uVar5 < 0x8fe) {
          FUN_08006f8c(1);
          *puVar7 = 3;
          puVar7[1] = 1;
        }
        else if (uVar5 < 0xafd) {
          FUN_08006f8c(1);
          *puVar7 = 2;
          puVar7[1] = 1;
        }
        else if (uVar5 < 0xcfc) {
          FUN_08006f8c(0);
          *puVar7 = 1;
          puVar7[1] = 0;
        }
        else {
          FUN_08006f8c(0);
          *puVar7 = 0;
          puVar7[1] = 0;
        }
        goto LAB_08007a50;
      }
      FUN_08006f8c(2);
      uVar6 = 4;
    }
    *puVar7 = uVar6;
    puVar7[1] = 2;
  }
LAB_08007a50:
  if (*piVar3 == 0) {
    FUN_08003910();
  }
  puVar2 = DAT_08007a80;
  DAT_08007a80[2] = *puVar7;
  puVar2[3] = puVar7[1];
  if ((1 < *pbVar8) && (DAT_08007a80[1] != iVar9)) {
    *DAT_08007a88 = 0;
  }
  return;
}


