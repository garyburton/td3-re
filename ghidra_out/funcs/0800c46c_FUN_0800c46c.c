// 0800c46c FUN_0800c46c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c46c(int param_1,int param_2)

{
  if (param_2 == 1) {
    _DAT_5000000c = _DAT_5000000c & 0xbfffffff | 0x20000000;
  }
  else if (param_2 == 0) {
    _DAT_5000000c = _DAT_5000000c & 0xdfffffff | 0x40000000;
  }
  if (*(code **)(param_1 + 0x11c) != (code *)0x0) {
    (**(code **)(param_1 + 0x11c))(0x32);
  }
  return 0;
}


