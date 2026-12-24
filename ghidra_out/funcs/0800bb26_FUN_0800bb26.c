// 0800bb26 FUN_0800bb26

undefined4 FUN_0800bb26(int param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    return *(undefined4 *)(param_1 + 0x34);
  }
  if (param_2 == 1) {
    return *(undefined4 *)(param_1 + 0x38);
  }
  if (param_2 == 2) {
    return *(undefined4 *)(param_1 + 0x3c);
  }
  if (param_2 == 3) {
    uVar1 = *(undefined4 *)(param_1 + 0x40);
  }
  return uVar1;
}


