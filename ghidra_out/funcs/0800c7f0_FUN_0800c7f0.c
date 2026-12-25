// 0800c7f0 FUN_0800c7f0

void FUN_0800c7f0(int param_1,uint param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  param_2 = param_2 & 0x7f;
  param_1 = param_1 + param_2 * 0x18;
  *(undefined4 *)(param_1 + 0xa4) = param_3;
  iVar4 = param_2 * 0x20;
  *(int *)(param_1 + 0xa8) = param_4;
  *(undefined4 *)(param_1 + 0xac) = 0;
  uVar1 = *(uint *)(&DAT_50000b00 + iVar4);
  iVar5 = *(int *)(param_1 + 0xa8);
  uVar3 = *(uint *)(&DAT_50000b10 + iVar4) & 0xfff80000 & DAT_0800c86c;
  if ((iVar5 == 0) || (param_2 == 0)) {
    uVar3 = *(uint *)(param_1 + 0xa0) | uVar3 | 0x80000;
  }
  else {
    uVar2 = *(uint *)(param_1 + 0xa0);
    uVar3 = uVar3 | ((iVar5 + uVar2) - 1) / uVar2 << 0x13;
    uVar3 = ((uVar3 & 0x1fffffff) >> 0x13) * uVar2 | uVar3;
  }
  *(uint *)(&DAT_50000b10 + iVar4) = uVar3;
  if (*(char *)(param_1 + 0x9c) == '\x01') {
    if (*(char *)(param_1 + 0x9d) == '\0') {
      uVar1 = uVar1 | 0x10000000;
    }
    else {
      uVar1 = uVar1 | 0x20000000;
    }
  }
  *(uint *)(&DAT_50000b00 + iVar4) = uVar1 | 0x84000000;
  return;
}


