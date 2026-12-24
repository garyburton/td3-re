// 08006868 FUN_08006868

int FUN_08006868(undefined1 *param_1,undefined1 *param_2,uint param_3)

{
  int iVar1;
  undefined1 *puVar2;
  
  iVar1 = 0;
  for (; 3 < param_3; param_3 = param_3 - 3) {
    *param_2 = 4;
    param_2[1] = *param_1;
    puVar2 = param_1 + 2;
    param_2[2] = param_1[1];
    param_1 = param_1 + 3;
    iVar1 = iVar1 + 4;
    param_2[3] = *puVar2;
    param_2 = param_2 + 4;
  }
  if (param_3 == 1) {
    *param_2 = 5;
    param_2[1] = *param_1;
    param_2[2] = 0;
  }
  else {
    if (param_3 != 2) {
      if (param_3 != 3) {
        return iVar1;
      }
      *param_2 = 7;
      param_2[1] = *param_1;
      param_2[2] = param_1[1];
      param_2[3] = param_1[2];
      goto LAB_080068d0;
    }
    *param_2 = 6;
    param_2[1] = *param_1;
    param_2[2] = param_1[1];
  }
  param_2[3] = 0;
LAB_080068d0:
  return iVar1 + 4;
}


