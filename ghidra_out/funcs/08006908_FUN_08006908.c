// 08006908 FUN_08006908

void FUN_08006908(void)

{
  int iVar1;
  
  FUN_08009a94();
  iVar1 = DAT_08006928;
  FUN_0800b354(DAT_08006928);
  FUN_0800b0d8(2);
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xffffffbf;
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) | 0x40;
  return;
}


