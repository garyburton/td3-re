// 0800c234 FUN_0800c234

void FUN_0800c234(uint *param_1,uint param_2)

{
  *param_1 = *param_1 & 0xfffffff7;
  *param_1 = *param_1 | param_2;
  return;
}


