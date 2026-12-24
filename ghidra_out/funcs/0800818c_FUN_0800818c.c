// 0800818c FUN_0800818c

void FUN_0800818c(void)

{
  uint uVar1;
  
  if (*DAT_080081a4 == 0) {
    uVar1 = *(uint *)(DAT_080081a8 + 4) & 0xfffffffb;
  }
  else {
    uVar1 = *(uint *)(DAT_080081a8 + 4) | 4;
  }
  *(uint *)(DAT_080081a8 + 4) = uVar1;
  return;
}


