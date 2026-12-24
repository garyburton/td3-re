// 08008a38 FUN_08008a38

void FUN_08008a38(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_08008a80;
  uVar2 = (DAT_08008a84 / *(uint *)(DAT_08008a80 + 4) + 0xc) / 0x18;
  uVar3 = 0x186a;
  *(uint *)(DAT_08008a80 + 0x18) = uVar2;
  if ((0x186a < uVar2) || (uVar3 = 0x340, uVar2 < 0x340)) {
    *(undefined4 *)(iVar1 + 0x18) = uVar3;
  }
  *(undefined4 *)(iVar1 + 0x1c) = 0x68f;
  while (0xffff < *(uint *)(iVar1 + 0x18)) {
    *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) + 2 >> 2;
    *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) << 2;
  }
  return;
}


