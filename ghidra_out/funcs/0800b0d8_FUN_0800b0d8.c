// 0800b0d8 FUN_0800b0d8

void FUN_0800b0d8(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800b0ec + param_1 * 0x14;
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) | 1;
  return;
}


