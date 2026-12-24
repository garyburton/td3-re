// 0800c870 FUN_0800c870

void FUN_0800c870(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = (param_2 & 0x7f) * 0x20;
  if (param_2 >> 7 == 0) {
    *(uint *)(iVar1 + 0x50000b00) = *(uint *)(iVar1 + 0x50000b00) | 0x200000;
    return;
  }
  uVar2 = *(uint *)(iVar1 + 0x50000900);
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 | 0x40000000;
  }
  *(uint *)(iVar1 + 0x50000900) = uVar2 | 0x200000;
  return;
}


