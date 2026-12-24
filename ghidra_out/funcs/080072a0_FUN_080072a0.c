// 080072a0 FUN_080072a0

void FUN_080072a0(undefined4 param_1,undefined4 param_2)

{
  uint *puVar1;
  int iVar2;
  char *pcVar3;
  byte *pbVar4;
  undefined1 uVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  uint extraout_r1;
  uint extraout_r1_00;
  uint *puVar9;
  uint *puVar10;
  uint *puVar11;
  byte local_26;
  undefined1 local_25;
  
  pcVar3 = DAT_080073b0;
  iVar2 = DAT_080073ac;
  puVar1 = DAT_080073a8;
  puVar9 = (uint *)DAT_080073a8[2];
  local_25 = (undefined1)((uint)param_1 >> 0x18);
  local_26 = (byte)((uint)param_1 >> 0x10);
  if ((*(char *)(DAT_080073ac + 1) != '\x03') && (*(int *)(DAT_080073ac + 0x20) == 0)) {
    uVar8 = 0;
    puVar7 = puVar9;
    puVar11 = puVar9;
    while( true ) {
      puVar10 = puVar7;
      if (*(uint *)(DAT_080073ac + 0x18) <= uVar8) {
        return;
      }
      if ((*puVar10 == (uint)local_26) && ((char)puVar10[2] == '\x01')) break;
      if ((char)puVar10[2] == '\0') {
        puVar9 = puVar10;
      }
      uVar8 = uVar8 + 1;
      puVar7 = (uint *)puVar10[3];
      puVar11 = puVar10;
    }
    uVar8 = puVar10[1];
    if (uVar8 == 0) {
      FUN_080041a8();
      FUN_080074f0(*pcVar3 != '\0');
      if (*(uint *)(iVar2 + 0x10) < 2) goto LAB_0800736e;
      uVar8 = (uint)(byte)puVar10[1];
    }
    FUN_08007c6c(uVar8 & 0xff,local_26,local_25);
LAB_0800736e:
    *puVar10 = 0;
    *(undefined1 *)(puVar10 + 2) = 0;
    puVar7 = (uint *)puVar1[2];
    if (puVar10 == puVar7) {
      return;
    }
    puVar11[3] = puVar10[3];
    if ((char)puVar9[2] == '\x01') {
      puVar10[3] = (uint)puVar7;
      puVar1[2] = (uint)puVar10;
      return;
    }
    puVar10[3] = puVar9[3];
    puVar9[3] = (uint)puVar10;
    return;
  }
  FUN_08006530(local_26,local_25);
  pbVar4 = DAT_080073b4;
  uVar8 = (uint)*DAT_080073b4;
  if (uVar8 == 0) {
    *puVar1 = 0;
    FUN_08007c6c(0,local_26,local_25);
    uVar5 = 0;
    uVar8 = extraout_r1_00;
    if (*pcVar3 == '\0') goto LAB_08007312;
  }
  else {
    uVar6 = *puVar1;
    if (uVar6 != uVar8) {
      if (uVar6 != 0) {
        FUN_08007c6c(0,uVar6 & 0xff,0x40);
      }
      FUN_08007c88(0,*pbVar4,local_25);
      *puVar1 = (uint)*pbVar4;
      uVar8 = extraout_r1;
    }
  }
  uVar5 = 1;
LAB_08007312:
  FUN_080074f0(uVar5,uVar8,param_1,param_2);
  return;
}


