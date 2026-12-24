// 0800c2a4 FUN_0800c2a4

undefined4 FUN_0800c2a4(undefined1 *param_1,int param_2)

{
  param_1[1] = 1;
  *(undefined2 *)(param_1 + 8) = 0x40;
  if (param_2 == 1) {
    *param_1 = 1;
    param_1[3] = 8;
    param_1[4] = 4;
    *(undefined2 *)(param_1 + 10) = 0x140;
    param_1[2] = 2;
  }
  return 0;
}


