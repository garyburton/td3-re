// 080033e0 FUN_080033e0

void FUN_080033e0(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar1 = DAT_08003430;
  uVar3 = 0;
  iVar7 = DAT_08003430 + -100;
  do {
    uVar4 = *(uint *)(iVar1 + uVar3 * 4);
    uVar2 = *(uint *)(iVar1 + uVar3 * 4 + 4);
    if (uVar4 < uVar2) {
      iVar5 = uVar2 - uVar4;
    }
    else {
      iVar5 = 0;
    }
    uVar2 = 0;
    do {
      uVar6 = uVar2 * iVar5;
      iVar8 = uVar2 + uVar3 * 0xc;
      uVar2 = uVar2 + 1;
      *(short *)(iVar7 + iVar8 * 2) = (short)(uVar6 / 0xc) + (short)uVar4;
    } while (uVar2 < 0xc);
    uVar3 = uVar3 + 1;
  } while (uVar3 < 4);
  *(undefined2 *)(iVar1 + -4) = *(undefined2 *)(iVar1 + 0x10);
  return;
}


