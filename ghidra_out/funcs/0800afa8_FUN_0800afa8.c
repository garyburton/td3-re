// 0800afa8 FUN_0800afa8

void FUN_0800afa8(int param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  
  puVar1 = DAT_0800b000;
  puVar3 = DAT_0800b000 + -1;
  if (param_2 == 0) {
    if (param_1 * 0x800000 < 0) {
      *puVar3 = *puVar3 & 0xfffffeff;
    }
    if (param_1 << 0x15 < 0) {
      *puVar3 = *puVar3 & 0xfffffbff;
    }
    if (-1 < param_1 << 0x1e) {
      return;
    }
    uVar2 = *puVar1 & 0xfffffffd;
  }
  else {
    if (param_1 * 0x800000 < 0) {
      *puVar3 = *puVar3 | 0x100;
    }
    if (param_1 << 0x15 < 0) {
      *puVar3 = *puVar3 | 0x400;
    }
    if (-1 < param_1 << 0x1e) {
      return;
    }
    uVar2 = *puVar1 | 2;
  }
  *puVar1 = uVar2;
  return;
}


