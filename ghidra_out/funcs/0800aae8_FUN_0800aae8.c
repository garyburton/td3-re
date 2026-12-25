// 0800aae8 FUN_0800aae8

void FUN_0800aae8(undefined1 *param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  undefined1 *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  iVar2 = DAT_0800ab1c;
  puVar1 = DAT_0800ab18;
  uVar7 = *DAT_0800ab18;
  for (uVar4 = 0; uVar4 < param_2; uVar4 = uVar4 + 1) {
    uVar6 = puVar1[1];
    uVar5 = uVar6 + 1 & 0x3ff;
    puVar3 = param_1;
    if (uVar5 != uVar7) {
      puVar3 = param_1 + 1;
      *(undefined1 *)(iVar2 + uVar6) = *param_1;
      puVar1[1] = uVar5;
    }
    param_1 = puVar3;
  }
  return;
}


