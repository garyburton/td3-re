// 08008c2c FUN_08008c2c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008c2c(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  
  puVar2 = DAT_08008cd8;
  iVar1 = DAT_08008cd0;
  uVar6 = (*(uint *)(DAT_08008cd0 + 0x10) & 2) != 0;
  uVar7 = (*(uint *)(DAT_08008cd0 + 0x10) & 1) == 0;
  if ((bool)uVar7) {
    return;
  }
  if ((*DAT_08008cd4 != '\0') || (DAT_08008cd8[3] == 0)) goto LAB_08008cb8;
  uVar4 = *DAT_08008cd8;
  uVar5 = DAT_08008cd8[2];
  if (DAT_08008cd8[4] == 0) {
    uVar3 = FUN_0800d434(uVar4,DAT_08008cd8[1]);
    uVar4 = FUN_0800d630(0x3f800000,uVar4);
    uVar4 = FUN_0800d434(uVar4,uVar5);
    uVar4 = FUN_0800d220(uVar4,uVar3);
    puVar2[1] = uVar4;
    FUN_0800d3cc(uVar4,uVar5);
    if (!(bool)uVar6 || (bool)uVar7) goto LAB_08008ca4;
  }
  else {
    uVar3 = FUN_0800d434(uVar4,DAT_08008cd8[1]);
    uVar4 = FUN_0800d630(0x3f800000,uVar4);
    uVar4 = FUN_0800d434(uVar4,uVar5);
    uVar4 = FUN_0800d220(uVar4,uVar3);
    puVar2[1] = uVar4;
    FUN_0800d5cc(uVar4,uVar5);
    if (!(bool)uVar6 || (bool)uVar7) {
LAB_08008ca4:
      puVar2[3] = 0;
      puVar2[1] = puVar2[2];
    }
  }
  _DAT_40000034 = FUN_0800d364(puVar2[1]);
LAB_08008cb8:
  FUN_080083dc();
  *(int *)(DAT_08008cdc + 8) = *(int *)(DAT_08008cdc + 8) + 1;
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xfffffffe;
  return;
}


