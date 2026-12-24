// 0800add4 FUN_0800add4

void FUN_0800add4(uint param_1,char param_2)

{
  if ((int)param_1 < 0) {
    *(char *)((param_1 & 0xf) + 0xe000ed14) = param_2 << 4;
    return;
  }
  *(char *)(param_1 + 0xe000e400) = param_2 << 4;
  return;
}


