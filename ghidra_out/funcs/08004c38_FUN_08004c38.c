// 08004c38 FUN_08004c38

undefined4 FUN_08004c38(int param_1,undefined4 param_2)

{
  switch(param_2) {
  case 0:
  case 9:
    if (param_1 != 0x2b) {
      return 0;
    }
    break;
  case 1:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 10:
  case 0xb:
    if (9 < param_1 - 0x30U) {
      return 0;
    }
    break;
  case 2:
    if (param_1 != 0x2e) {
      return 0;
    }
    break;
  case 8:
    if (param_1 != 0x45) {
      return 0;
    }
  }
  return 1;
}


