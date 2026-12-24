// 0800ae78 FUN_0800ae78

void FUN_0800ae78(int param_1)

{
  uint uVar1;
  
  if (param_1 == 0) {
    uVar1 = *DAT_0800ae90 & 0xfffff7ff;
  }
  else {
    uVar1 = *DAT_0800ae90 | 0x800;
  }
  *DAT_0800ae90 = uVar1;
  return;
}


