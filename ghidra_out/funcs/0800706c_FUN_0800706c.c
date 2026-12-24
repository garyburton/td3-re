// 0800706c FUN_0800706c

void FUN_0800706c(uint param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar3 = DAT_080070a8;
  puVar2 = DAT_080070a4;
  iVar1 = DAT_080070a0;
  uVar4 = (uint)*(byte *)(DAT_080070a0 + 1);
  if (param_1 + uVar4 < 0x31) {
    uVar5 = (uint)*(ushort *)(DAT_080070a8 + (param_1 + uVar4) * 2);
  }
  else {
    uVar5 = DAT_080070a4[4];
  }
  uVar6 = (uint)*(ushort *)(DAT_080070a8 + param_1 * 2);
  *(uint *)(DAT_080070a0 + 0x2c) = uVar5 - uVar6;
  if (param_1 < uVar4) {
    uVar4 = *puVar2;
  }
  else {
    uVar4 = (uint)*(ushort *)(iVar3 + (param_1 - uVar4) * 2);
  }
  *(uint *)(iVar1 + 0x30) = uVar6 - uVar4;
  return;
}


