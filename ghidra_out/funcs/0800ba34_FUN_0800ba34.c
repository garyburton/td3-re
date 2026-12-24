// 0800ba34 FUN_0800ba34

void FUN_0800ba34(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = DAT_0800ba8c;
  iVar4 = (param_2 & 3) << 2;
  uVar2 = param_1 << iVar4;
  uVar3 = ~(0xf << iVar4);
  param_2 = param_2 >> 2;
  if (param_2 == 0) {
    *(uint *)(DAT_0800ba8c + 8) = *(uint *)(DAT_0800ba8c + 8) & uVar3;
    *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) | uVar2;
    return;
  }
  if (param_2 == 1) {
    *(uint *)(DAT_0800ba8c + 0xc) = *(uint *)(DAT_0800ba8c + 0xc) & uVar3;
    *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | uVar2;
    return;
  }
  if (param_2 == 2) {
    *(uint *)(DAT_0800ba8c + 0x10) = *(uint *)(DAT_0800ba8c + 0x10) & uVar3;
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | uVar2;
    return;
  }
  if (param_2 == 3) {
    *(uint *)(DAT_0800ba8c + 0x14) = *(uint *)(DAT_0800ba8c + 0x14) & uVar3;
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | uVar2;
  }
  return;
}


