// 0800b47a FUN_0800b47a

void FUN_0800b47a(int param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if (param_2 == 1) {
    uVar1 = *(uint *)(param_1 + 4) | param_4;
  }
  else {
    uVar1 = *(uint *)(param_1 + 4) & ~param_4;
  }
  *(uint *)(param_1 + 4) = uVar1;
  uVar1 = *(uint *)(param_1 + 8);
  if (param_3 == 0xffff) {
    uVar3 = *(uint *)(param_1 + 0x3c);
    uVar2 = 0;
    do {
      uVar4 = 1 << (uVar2 & 0xff);
      if ((uVar4 & param_4) != 0) {
        uVar1 = 3 << ((uVar2 & 0x7f) << 1) | uVar1;
        uVar3 = uVar3 | uVar4;
      }
      uVar2 = uVar2 + 1 & 0xffff;
    } while (uVar2 < 0x10);
    *(uint *)(param_1 + 8) = uVar1;
    *(uint *)(param_1 + 0x3c) = uVar3;
    return;
  }
  uVar2 = 0;
  do {
    if ((1 << (uVar2 & 0xff) & param_4) != 0) {
      uVar1 = param_3 << (uVar2 << 1 & 0xff) | uVar1 & ~(3 << (uVar2 << 1 & 0xff));
    }
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x10);
  *(uint *)(param_1 + 8) = uVar1;
  return;
}


