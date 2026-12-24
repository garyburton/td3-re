// 0800aebc FUN_0800aebc

void FUN_0800aebc(int param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = DAT_0800aef4;
  if (param_2 == 0) {
    if (param_1 << 0x1f != 0) {
      *DAT_0800aef4 = *DAT_0800aef4 & 0xffefffff;
    }
    if (-1 < param_1 << 0x1e) {
      return;
    }
    uVar2 = *puVar1 & 0xffff7fff;
  }
  else {
    if (param_1 << 0x1f != 0) {
      *DAT_0800aef4 = *DAT_0800aef4 | 0x100000;
    }
    if (-1 < param_1 << 0x1e) {
      return;
    }
    uVar2 = *puVar1 | 0x8000;
  }
  *puVar1 = uVar2;
  return;
}


