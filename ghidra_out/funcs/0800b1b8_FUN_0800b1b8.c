// 0800b1b8 FUN_0800b1b8

void FUN_0800b1b8(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800b1cc + param_1 * 0x14;
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xffffbfff;
  return;
}


