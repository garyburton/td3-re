// 0800b0c0 FUN_0800b0c0

void FUN_0800b0c0(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800b0d4 + param_1 * 0x14;
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xfffffffe;
  return;
}


