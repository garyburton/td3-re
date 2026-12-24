// 0800bdd6 FUN_0800bdd6

void FUN_0800bdd6(int param_1,int param_2,undefined4 param_3)

{
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0x34) = param_3;
    return;
  }
  if (param_2 == 1) {
    *(undefined4 *)(param_1 + 0x38) = param_3;
    return;
  }
  if (param_2 == 2) {
    *(undefined4 *)(param_1 + 0x3c) = param_3;
    return;
  }
  if (param_2 == 3) {
    *(undefined4 *)(param_1 + 0x40) = param_3;
  }
  return;
}


