// 0800c224 FUN_0800c224

void FUN_0800c224(uint *param_1,uint param_2)

{
  *param_1 = *param_1 & 0xfffffffb;
  *param_1 = *param_1 | param_2;
  return;
}


