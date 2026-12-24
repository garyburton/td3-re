// 0800b0f0 FUN_0800b0f0

void FUN_0800b0f0(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800b104 + param_1 * 0x14;
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) | 0x20;
  return;
}


