// 0800cfcc FUN_0800cfcc

undefined4 FUN_0800cfcc(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0xe) == '\x03') {
      uVar2 = *(uint *)(param_1 + 0xa0);
      if (uVar2 < *(uint *)(param_1 + 0x18)) {
        uVar1 = *(uint *)(param_1 + 0x18) - uVar2;
        *(uint *)(param_1 + 0x18) = uVar1;
        if (uVar2 <= uVar1) {
          uVar1 = uVar2;
        }
        FUN_0800c7f0(param_1,0,*(undefined4 *)(param_1 + 0xa4),uVar1 & 0xffff);
      }
      else {
        if (*(char *)(param_1 + 0xd) == '\x03') {
          (**(code **)(param_1 + 0x114))(param_1,0);
        }
        FUN_0800c5ca(param_1);
      }
    }
  }
  else if (*(char *)(param_1 + 0xd) == '\x03') {
    (**(code **)(param_1 + 0x114))(param_1,0,param_2);
  }
  return 0;
}


