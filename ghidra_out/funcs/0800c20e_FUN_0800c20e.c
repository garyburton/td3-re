// 0800c20e FUN_0800c20e

bool FUN_0800c20e(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + (param_2 >> 6)) & 1 << (param_2 & 0x1f)) != 0;
}


