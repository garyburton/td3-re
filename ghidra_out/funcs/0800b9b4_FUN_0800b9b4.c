// 0800b9b4 FUN_0800b9b4

void FUN_0800b9b4(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_0800b9cc + (param_1 >> 6));
  *puVar1 = *puVar1 | 1 << (param_1 & 0x1f);
  return;
}


