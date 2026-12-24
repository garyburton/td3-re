// 0800bdf4 FUN_0800bdf4

void FUN_0800bdf4(int param_1,int param_2,uint param_3)

{
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xfffffff7;
    param_3 = *(uint *)(param_1 + 0x18) | param_3;
  }
  else {
    if (param_2 != 1) {
      if (param_2 == 2) {
        *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xfffffff7;
        param_3 = *(uint *)(param_1 + 0x1c) | param_3;
      }
      else {
        if (param_2 != 3) {
          return;
        }
        *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xfffff7ff;
        param_3 = *(uint *)(param_1 + 0x1c) | param_3 << 8;
      }
      *(uint *)(param_1 + 0x1c) = param_3;
      return;
    }
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xfffff7ff;
    param_3 = *(uint *)(param_1 + 0x18) | param_3 << 8;
  }
  *(uint *)(param_1 + 0x18) = param_3;
  return;
}


