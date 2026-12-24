// 0800bf18 FUN_0800bf18

bool FUN_0800bf18(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + 0x10) & param_2) != 0;
}


