// 08006cc4 FUN_08006cc4

void FUN_08006cc4(uint param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  FUN_08002e9c();
  iVar1 = DAT_08006d4c;
  if (param_1 < 200) {
    if (99 < param_1) {
      param_1 = param_1 - 100;
      *(uint *)(DAT_08006d4c + 4) = *(uint *)(DAT_08006d4c + 4) | 0x40;
    }
  }
  else {
    param_1 = param_1 - 200;
    *(uint *)(DAT_08006d4c + 4) = *(uint *)(DAT_08006d4c + 4) | 0x20;
  }
  puVar2 = DAT_08006d50;
  uVar4 = param_1 % 10;
  param_1 = param_1 / 10;
  if (*DAT_08006d50 < 0x32) {
    uVar5 = *DAT_08006d50 + 1;
  }
  else {
    uVar5 = 0;
  }
  *DAT_08006d50 = uVar5;
  iVar3 = DAT_08006d54;
  if (param_1 == uVar4) {
    uVar4 = *puVar2;
    if ((0x18 < uVar4) && (8 < uVar4 - 0x21)) {
      return;
    }
    uVar4 = *(uint *)(DAT_08006d54 + param_1 * 4);
  }
  else {
    if (param_1 != 0) {
      *(uint *)(iVar1 + 4) = *(uint *)(DAT_08006d54 + param_1 * 4) | *(uint *)(iVar1 + 4);
    }
    if (0x18 < *puVar2) {
      uVar4 = *(uint *)(iVar1 + 4) & ~*(uint *)(iVar3 + uVar4 * 4);
      goto LAB_08006d46;
    }
    uVar4 = *(uint *)(iVar3 + uVar4 * 4);
  }
  uVar4 = uVar4 | *(uint *)(iVar1 + 4);
LAB_08006d46:
  *(uint *)(iVar1 + 4) = uVar4;
  return;
}


