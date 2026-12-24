// 0800aba8 FUN_0800aba8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800aba8(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  undefined2 *puVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  
  iVar4 = DAT_0800ac38;
  pcVar3 = DAT_0800ac34;
  puVar8 = (uint *)(DAT_0800ac34 + (uint)(byte)DAT_0800ac34[1] * 4 + 0x10);
  if (*DAT_0800ac34 == '@') {
    uVar6 = 0;
    do {
      *(undefined4 *)(iVar4 + uVar6 * 4) = *(undefined4 *)(pcVar3 + uVar6 * 4 + 0x10);
      puVar5 = DAT_0800ac70;
      uVar6 = uVar6 + 1;
    } while (uVar6 < 5);
    *DAT_0800ac70 = 0x6a;
    iVar4 = DAT_0800ac74;
    uVar6 = 0;
    do {
      uVar7 = uVar6 + 1;
      puVar5[uVar6 + 1] = *(undefined2 *)(iVar4 + uVar6 * 4 + 0x10);
      uVar6 = uVar7;
    } while (uVar7 < 5);
    FUN_08003b06(0x3100,DAT_0800ac70,0xc);
    FUN_080033e0();
    return;
  }
  if (*DAT_0800ac34 == ' ') {
    FUN_08003374(1);
    uVar6 = 0;
    do {
      iVar2 = uVar6 * 4;
      iVar1 = uVar6 * 4;
      uVar6 = uVar6 + 1;
      *(undefined4 *)(pcVar3 + iVar2 + 0x10) = *(undefined4 *)(iVar4 + iVar1);
    } while (uVar6 < 5);
  }
  else if (DAT_0800ac34[2] == '\x01') {
    uVar6 = *(int *)(DAT_0800ac34 + 4) + *puVar8;
    *puVar8 = uVar6;
    if (0x419f < uVar6) {
      *puVar8 = 0x419f;
    }
  }
  else if (DAT_0800ac34[2] == '\x02') {
    if (*puVar8 < 0x24) {
      uVar6 = 0;
    }
    else {
      uVar6 = *puVar8 - *(int *)(DAT_0800ac34 + 4);
    }
    *puVar8 = uVar6;
  }
  _DAT_40000034 = *puVar8;
  return;
}


