// 0800c12c FUN_0800c12c

void FUN_0800c12c(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 1) {
    uVar1 = *(uint *)(param_1 + 0x44) | 0x8000;
  }
  else {
    uVar1 = *(uint *)(param_1 + 0x44) & 0xffff7fff;
  }
  *(uint *)(param_1 + 0x44) = uVar1;
  return;
}


