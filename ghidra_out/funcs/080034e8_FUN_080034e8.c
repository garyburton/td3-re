// 080034e8 FUN_080034e8

void FUN_080034e8(void)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int extraout_r3;
  int extraout_r3_00;
  undefined4 unaff_r4;
  undefined1 *puVar9;
  undefined4 unaff_r5;
  int iVar10;
  undefined4 unaff_r6;
  int iVar11;
  
  iVar3 = FUN_08009648();
  pbVar2 = DAT_0800355c;
  puVar9 = (undefined1 *)(DAT_08003558 + (uint)*DAT_0800355c);
  if ((((6 < *DAT_08003560) || (*DAT_08003564 == 0)) || (*DAT_08003568 != 0)) ||
     (*DAT_0800356c != '\0')) {
    return;
  }
  bVar1 = *(byte *)(DAT_08003558 + 0xfa);
  if (((uint)*DAT_0800355c < (uint)bVar1) && (bVar1 != 0)) {
    *(byte *)(DAT_08003558 + 0xfa) = bVar1 - 1;
    FUN_08003b06(iVar3 + 0xfa,DAT_08003558 + 0xfa,1);
  }
  for (uVar4 = (uint)*pbVar2; uVar4 < 0xf9; uVar4 = uVar4 + 1) {
    *puVar9 = puVar9[1];
    puVar9 = puVar9 + 1;
  }
  *puVar9 = 0;
  uVar4 = (uint)*DAT_080096e4;
  iVar10 = DAT_080096e8 + 0x80;
  iVar11 = DAT_080096e8 + 0xc0;
  iVar8 = iVar3 + uVar4;
  iVar5 = DAT_080096e8 + uVar4;
  if (uVar4 < 0x40) {
    FUN_08003b06(iVar8,iVar5,0x40 - uVar4,iVar8,unaff_r4,unaff_r5,unaff_r6);
    FUN_080034d8(5);
    iVar6 = 0x40;
    iVar5 = DAT_080096e8 + 0x40;
    iVar8 = iVar3 + 0x40;
    iVar7 = extraout_r3;
LAB_080096a6:
    FUN_08003b06(iVar8,iVar5,iVar6,iVar7,unaff_r4,unaff_r5,unaff_r6);
    FUN_080034d8(5);
    iVar7 = 0x40;
    iVar8 = iVar3 + 0x80;
    iVar5 = iVar10;
    iVar10 = extraout_r3_00;
  }
  else {
    if (uVar4 < 0x80) {
      iVar6 = 0x80 - uVar4;
      iVar7 = iVar8;
      goto LAB_080096a6;
    }
    if (0xbf < uVar4) {
      iVar10 = 0xfa - uVar4;
      goto LAB_080096da;
    }
    iVar7 = 0xc0 - uVar4;
    iVar10 = iVar8;
  }
  FUN_08003b06(iVar8,iVar5,iVar7,iVar10,unaff_r4,unaff_r5,unaff_r6);
  FUN_080034d8(5);
  iVar10 = 0x3a;
  iVar8 = iVar3 + 0xc0;
  iVar5 = iVar11;
LAB_080096da:
  FUN_08003b06(iVar8,iVar5,iVar10);
  return;
}


