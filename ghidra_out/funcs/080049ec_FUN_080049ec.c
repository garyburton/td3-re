// 080049ec FUN_080049ec

void FUN_080049ec(int param_1)

{
  bool bVar1;
  
  param_1 = param_1 << 3;
  do {
    bVar1 = param_1 != 0;
    param_1 = param_1 + -1;
  } while (bVar1);
  return;
}


