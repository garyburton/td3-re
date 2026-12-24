// 080031f4 FUN_080031f4

void FUN_080031f4(void)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  
  iVar6 = DAT_08003264;
  pbVar2 = DAT_0800325c;
  uVar5 = DAT_08003260 * (uint)*DAT_0800325c;
  uVar3 = *(uint *)(DAT_0800325c + 0x20);
  if (uVar5 < uVar3) {
    uVar3 = uVar3 - uVar5;
  }
  else {
    uVar3 = uVar5 - uVar3;
  }
  uVar7 = *(uint *)(DAT_0800325c + 0x1c);
  if (uVar5 < uVar7) {
    uVar7 = uVar7 - uVar5;
  }
  else {
    uVar7 = uVar5 - uVar7;
  }
  if (uVar3 < uVar7) {
    iVar4 = FUN_08003e00();
    if (iVar4 == 0) {
      return;
    }
    iVar6 = iVar6 + (uint)*pbVar2 * 4;
    if (pbVar2[1] == 2) {
      iVar4 = *(int *)(pbVar2 + 0x24) + -1;
    }
    else {
      iVar4 = *(int *)(pbVar2 + 0x24) + 1;
    }
  }
  else {
    iVar4 = FUN_08003e00(uVar7);
    if (iVar4 == 0) {
      return;
    }
    iVar4 = *(int *)(pbVar2 + 0x24);
    iVar6 = iVar6 + (uint)*pbVar2 * 4;
  }
  *(int *)(iVar6 + -4) = iVar4;
  pbVar2 = DAT_0800313c;
  bVar1 = *DAT_0800313c;
  if (bVar1 < 5) {
    iVar6 = *DAT_08003140;
    iVar4 = DAT_08003140[bVar1 - 1];
    *(int *)(DAT_0800313c + 0x24) = iVar6 + iVar4;
    pbVar2[1] = 0;
    *pbVar2 = bVar1 + 1;
    FUN_08004344(iVar6 + iVar4,0x3f,10);
    return;
  }
  pbVar2[8] = 1;
  pbVar2[9] = 0;
  pbVar2[10] = 0;
  pbVar2[0xb] = 0;
  FUN_08003f28();
  FUN_080074f0(1);
  FUN_08009a70(0x65);
  iVar6 = DAT_08003e3c;
  *(undefined4 *)(DAT_08003e3c + 4) = 0;
  *(undefined4 *)(iVar6 + 0x14) = 0;
  return;
}


