// 0800bfc4 FUN_0800bfc4

void FUN_0800bfc4(int param_1,int param_2,ushort *param_3)

{
  uint uVar1;
  
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffffe;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffff5;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)*param_3;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xfffffffc;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | (uint)param_3[1];
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xffffff0f;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | (uint)param_3[3] << 4;
    uVar1 = *(uint *)(param_1 + 0x20) | 1;
  }
  else if (param_2 == 1) {
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffffef;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffff5f;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)*param_3 << 4;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xfffffcff;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | (uint)param_3[1] << 8;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xffff0fff;
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | (uint)param_3[3] << 0xc;
    uVar1 = *(uint *)(param_1 + 0x20) | 0x10;
  }
  else if (param_2 == 2) {
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffeff;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffff5ff;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)*param_3 << 8;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xfffffffc;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | (uint)param_3[1];
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xffffff0f;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | (uint)param_3[3] << 4;
    uVar1 = *(uint *)(param_1 + 0x20) | 0x100;
  }
  else {
    if (param_2 != 3) goto LAB_0800c05e;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffefff;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffff5fff;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)*param_3 << 0xc;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xfffffcff;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | (uint)param_3[1] << 8;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xffff0fff;
    *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | (uint)param_3[3] << 0xc;
    uVar1 = *(uint *)(param_1 + 0x20) | 0x1000;
  }
  *(uint *)(param_1 + 0x20) = uVar1;
LAB_0800c05e:
  uVar1 = (uint)param_3[2];
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xfffffff3;
    uVar1 = *(uint *)(param_1 + 0x18) | uVar1;
  }
  else {
    if (param_2 != 1) {
      if (param_2 == 2) {
        *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xfffffff3;
        uVar1 = *(uint *)(param_1 + 0x1c) | uVar1;
      }
      else {
        if (param_2 != 3) {
          return;
        }
        *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) & 0xfffff3ff;
        uVar1 = *(uint *)(param_1 + 0x1c) | uVar1 << 8;
      }
      *(uint *)(param_1 + 0x1c) = uVar1;
      return;
    }
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) & 0xfffff3ff;
    uVar1 = *(uint *)(param_1 + 0x18) | uVar1 << 8;
  }
  *(uint *)(param_1 + 0x18) = uVar1;
  return;
}


