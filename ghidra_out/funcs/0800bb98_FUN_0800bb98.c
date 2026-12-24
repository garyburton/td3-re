// 0800bb98 FUN_0800bb98

void FUN_0800bb98(int param_1,int param_2,uint *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = DAT_0800bd7c;
  iVar1 = DAT_0800bd78;
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffffe;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | *param_3;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffffd;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)*(ushort *)((int)param_3 + 6);
    if ((((param_1 == iVar1) || (param_1 == iVar2)) || (param_1 == DAT_0800bd80)) ||
       (param_1 == DAT_0800bd84)) {
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffffb;
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)(ushort)param_3[1];
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffff7;
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)(ushort)param_3[2];
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffeff;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | (uint)*(ushort *)((int)param_3 + 10);
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffdff;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | (uint)(ushort)param_3[3];
    }
    uVar3 = *(uint *)(param_1 + 0x18) & 0xfffffffc;
  }
  else {
    if (param_2 != 1) {
      if (param_2 == 2) {
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffeff;
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | *param_3 << 8;
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffdff;
        *(uint *)(param_1 + 0x20) =
             *(uint *)(param_1 + 0x20) | (uint)*(ushort *)((int)param_3 + 6) << 8;
        if (param_1 == iVar1) {
          *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffbff;
          *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)(ushort)param_3[1] << 8;
          *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffff7ff;
          *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)(ushort)param_3[2] << 8;
          *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffefff;
          *(uint *)(param_1 + 4) =
               *(uint *)(param_1 + 4) | (uint)*(ushort *)((int)param_3 + 10) << 4;
          *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffdfff;
          *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | (uint)(ushort)param_3[3] << 4;
        }
        uVar3 = *(uint *)(param_1 + 0x1c) & 0xfffffffc;
      }
      else {
        if (param_2 != 3) {
          return;
        }
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffefff;
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | *param_3 << 0xc;
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffdfff;
        *(uint *)(param_1 + 0x20) =
             *(uint *)(param_1 + 0x20) | (uint)*(ushort *)((int)param_3 + 6) << 0xc;
        if (param_1 == iVar1) {
          *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffbfff;
          *(uint *)(param_1 + 4) =
               *(uint *)(param_1 + 4) | (uint)*(ushort *)((int)param_3 + 10) << 6;
        }
        uVar3 = *(uint *)(param_1 + 0x1c) & 0xfffffcff;
      }
      *(uint *)(param_1 + 0x1c) = uVar3;
      return;
    }
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffffef;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | *param_3 << 4;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffffdf;
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)*(ushort *)((int)param_3 + 6) << 4
    ;
    if (param_1 == iVar1) {
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffffbf;
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)(ushort)param_3[1] << 4;
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xffffff7f;
      *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) | (uint)(ushort)param_3[2] << 4;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffbff;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | (uint)*(ushort *)((int)param_3 + 10) << 2;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffff7ff;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | (uint)(ushort)param_3[3] << 2;
    }
    if (param_1 == iVar2) {
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffbff;
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | (uint)*(ushort *)((int)param_3 + 10) << 2;
    }
    uVar3 = *(uint *)(param_1 + 0x18) & 0xfffffcff;
  }
  *(uint *)(param_1 + 0x18) = uVar3;
  return;
}


