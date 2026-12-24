// 0800c8b0 FUN_0800c8b0

void FUN_0800c8b0(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  param_2 = param_2 & 0x7f;
  param_1 = param_1 + param_2 * 0x18;
  *(undefined4 *)(param_1 + 0x44) = param_3;
  *(undefined4 *)(param_1 + 0x48) = param_4;
  *(undefined4 *)(param_1 + 0x4c) = 0;
  iVar2 = param_2 * 0x20;
  uVar3 = *(uint *)(iVar2 + 0x50000900);
  uVar4 = *(uint *)(iVar2 + 0x50000910) & 0xfff80000 & DAT_0800c980;
  uVar5 = *(uint *)(param_1 + 0x48);
  pcVar1 = (char *)(param_1 + 0x3c);
  if (uVar5 == 0) {
    uVar4 = uVar4 | 0x80000;
  }
  else {
    uVar6 = *(uint *)(param_1 + 0x40);
    if (param_2 == 0) {
      if (uVar6 < uVar5) {
        *(uint *)(param_1 + 0x48) = uVar6;
      }
      uVar4 = uVar4 | 0x80000;
    }
    else {
      uVar4 = uVar4 | ((uVar5 + uVar6) - 1) / uVar6 << 0x13;
    }
    uVar4 = *(uint *)(param_1 + 0x48) | uVar4;
    if (*pcVar1 == '\x01') {
      uVar4 = uVar4 | 0x20000000;
    }
  }
  *(uint *)(iVar2 + 0x50000910) = uVar4;
  if (*pcVar1 == '\x01') {
    if (*DAT_0800c984 << 0x17 < 0) {
      uVar3 = uVar3 | 0x10000000;
    }
    else {
      uVar3 = uVar3 | 0x20000000;
    }
  }
  *(uint *)(iVar2 + 0x50000900) = uVar3 | 0x84000000;
  if (*pcVar1 == '\x01') {
    FUN_0800c448(*(undefined4 *)(param_1 + 0x44),param_2,*(undefined2 *)(param_1 + 0x48));
    return;
  }
  if (*(int *)(param_1 + 0x48) != 0) {
    DAT_0800c984[0xb] = DAT_0800c984[0xb] | 1 << param_2;
  }
  return;
}


