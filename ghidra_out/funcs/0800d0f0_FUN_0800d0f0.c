// 0800d0f0 FUN_0800d0f0

void FUN_0800d0f0(int param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  
  bVar1 = *param_2 & 0x60;
  if ((*param_2 & 0x60) == 0) {
    if ((*(char *)(param_1 + 0xd) != '\x02') && (*(char *)(param_1 + 0xd) != '\x03')) {
      return;
    }
    if (*(short *)(param_2 + 2) != 1) {
      if (*(short *)(param_2 + 2) != 2) {
        return;
      }
      if (param_2[4] != 0) {
        return;
      }
      goto LAB_0800d15c;
    }
    *(undefined4 *)(param_1 + 0x14) = 1;
  }
  else {
    if (bVar1 == 1) {
      if (*(char *)(param_1 + 0xd) != '\x02') {
        if (*(char *)(param_1 + 0xd) != '\x03') {
          return;
        }
        if (param_2[4] < 2) {
          return;
        }
      }
LAB_0800c68c:
      FUN_0800c870(param_1,0x80,param_3,param_4);
      FUN_0800c870(param_1,0);
      FUN_0800c414(param_1);
      return;
    }
    if (bVar1 != 2) goto LAB_0800c68c;
    if (*(char *)(param_1 + 0xd) == '\x02') {
      return;
    }
    if (*(char *)(param_1 + 0xd) != '\x03') {
      return;
    }
  }
  (**(code **)(param_1 + 0x110))(param_1);
LAB_0800d15c:
  FUN_0800c5ca(param_1);
  return;
}


