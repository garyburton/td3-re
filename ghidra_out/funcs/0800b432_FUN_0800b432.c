// 0800b432 FUN_0800b432

void FUN_0800b432(uint *param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar2 = *param_1;
  uVar3 = param_1[3];
  uVar1 = 0;
  do {
    if ((1 << (uVar1 & 0xff) & param_4) != 0) {
      uVar4 = uVar1 << 1;
      uVar5 = 3 << (uVar4 & 0xff);
      uVar2 = param_2 << (uVar4 & 0xff) | uVar2 & ~uVar5;
      uVar3 = param_3 << (uVar4 & 0xff) | uVar3 & ~uVar5;
    }
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0x10);
  *param_1 = uVar2;
  param_1[3] = uVar3;
  return;
}


