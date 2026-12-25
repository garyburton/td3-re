// 0800c5e8 FUN_0800c5e8

undefined4 FUN_0800c5e8(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0x1c) = param_3;
  *(undefined4 *)(param_1 + 0x18) = param_3;
  *(undefined1 *)(param_1 + 0xe) = 2;
  FUN_0800c8b0(param_1,0,param_2,param_3);
  return 0;
}


