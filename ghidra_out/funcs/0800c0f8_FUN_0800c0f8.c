// 0800c0f8 FUN_0800c0f8

void FUN_0800c0f8(int param_1,uint param_2)

{
  *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & ~param_2;
  return;
}


