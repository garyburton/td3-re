// 0800ca44 FUN_0800ca44

undefined4 FUN_0800ca44(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0xe) == '\x02') {
      uVar1 = *(uint *)(param_1 + 0x40);
      if (uVar1 < *(uint *)(param_1 + 0x18)) {
        *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) - uVar1;
        FUN_0800c8b0(param_1,0,*(undefined4 *)(param_1 + 0x44));
      }
      else {
        uVar2 = *(uint *)(param_1 + 0x1c);
        if (((uVar2 != uVar1 * (uVar2 / uVar1)) || (uVar2 < uVar1)) ||
           (*(uint *)(param_1 + 0x20) <= uVar2)) {
          if (*(char *)(param_1 + 0xd) == '\x03') {
            (**(code **)(param_1 + 0x114))(param_1,1,0);
          }
          FUN_0800c5ac(param_1);
          return 0;
        }
        FUN_0800c8b0(param_1,0,0);
        *(undefined4 *)(param_1 + 0x20) = 0;
      }
      FUN_0800c7f0(param_1,0,0);
    }
  }
  else if (*(char *)(param_1 + 0xd) == '\x03') {
    (**(code **)(param_1 + 0x114))(param_1,1,param_2);
  }
  return 0;
}


