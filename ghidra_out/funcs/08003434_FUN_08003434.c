// 08003434 FUN_08003434

void FUN_08003434(void)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  iVar1 = DAT_080034a4;
  pbVar2 = (byte *)(DAT_0800349c + 3);
  *(uint *)(DAT_080034a4 + 0x1c) = DAT_080034a0 * (*(byte *)(DAT_0800349c + 1) - 0x30);
  uVar4 = 10000;
  do {
    pbVar3 = pbVar2;
    iVar5 = (*pbVar3 - 0x30) * uVar4;
    uVar4 = uVar4 / 10;
    *(int *)(iVar1 + 0x1c) = iVar5 + *(int *)(iVar1 + 0x1c);
    pbVar2 = pbVar3 + 1;
  } while (uVar4 != 0);
  iVar5 = (pbVar3[3] - 0x30) * 10 + -0x30 + (uint)pbVar3[4];
  if (pbVar3[2] == 0x2b) {
    while (bVar6 = iVar5 != 0, iVar5 = iVar5 + -1, bVar6) {
      *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) * 10;
    }
    return;
  }
  while (bVar6 = iVar5 != 0, iVar5 = iVar5 + -1, bVar6) {
    *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) / 10;
  }
  return;
}


