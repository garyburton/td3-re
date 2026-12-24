// 080042cc FUN_080042cc

undefined4 FUN_080042cc(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 0xf0;
  if (uVar1 < 0xf0) {
    if (uVar1 == 0xb0) {
      return 0xb;
    }
    if (uVar1 < 0xb1) {
      if (uVar1 == 0x80) {
        return 8;
      }
      if (uVar1 == 0x90) {
        return 9;
      }
      if (uVar1 == 0xa0) {
        return 10;
      }
    }
    else {
      if (uVar1 == 0xc0) {
        return 0xc;
      }
      if (uVar1 == 0xd0) {
        return 0xd;
      }
      if (uVar1 == 0xe0) {
        return 0xe;
      }
    }
  }
  else {
    switch(param_1) {
    case 0xf0:
      return 4;
    case 0xf1:
    case 0xf3:
      return 2;
    case 0xf2:
      return 3;
    case 0xf4:
    case 0xf5:
    case 0xf6:
    case 0xf7:
      return 5;
    case 0xf8:
    case 0xf9:
    case 0xfa:
    case 0xfb:
    case 0xfc:
    case 0xfd:
    case 0xfe:
    case 0xff:
      return 0xf;
    }
  }
  return 0;
}


