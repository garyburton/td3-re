// 0800b9ec FUN_0800b9ec

void FUN_0800b9ec(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_0800ba04 + (param_1 >> 6));
  *puVar1 = *puVar1 | 1 << (param_1 & 0x1f);
  return;
}


