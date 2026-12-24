// 0800c610 FUN_0800c610

undefined4 FUN_0800c610(int param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  param_1 = param_1 + param_2 * 0x18;
  uVar1 = *(int *)(param_1 + 0x48) - *(int *)(param_1 + 0x4c);
  if (*(uint *)(param_1 + 0x40) < uVar1) {
    uVar1 = *(uint *)(param_1 + 0x40);
  }
  uVar1 = uVar1 + 3 >> 2;
  while( true ) {
    if ((*(uint *)(param_2 * 0x20 + 0x50000918) & 0xffff) <= uVar1) {
      return 1;
    }
    if (*(uint *)(param_1 + 0x48) <= *(uint *)(param_1 + 0x4c)) break;
    uVar3 = *(uint *)(param_1 + 0x48) - *(uint *)(param_1 + 0x4c);
    if (*(uint *)(param_1 + 0x40) < uVar3) {
      uVar3 = *(uint *)(param_1 + 0x40);
    }
    uVar1 = uVar3 + 3 >> 2;
    FUN_0800c448(*(undefined4 *)(param_1 + 0x44),param_2,uVar3 & 0xffff);
    *(uint *)(param_1 + 0x44) = *(int *)(param_1 + 0x44) + uVar3;
    iVar2 = *(int *)(param_1 + 0x4c) + uVar3;
    *(int *)(param_1 + 0x4c) = iVar2;
    if (*(int *)(param_1 + 0x48) == iVar2) {
      *DAT_0800c688 = *DAT_0800c688 & ~(1 << (param_2 & 0xff));
    }
  }
  return 1;
}


