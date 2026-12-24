// 08006b3c FUN_08006b3c

void FUN_08006b3c(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  
  iVar2 = DAT_08006ba0;
  iVar1 = DAT_08006b9c;
  if (*DAT_08006b98 == 0) {
    if (*DAT_08006bb0 != '\x01') {
      return;
    }
    if (*(int *)(DAT_08006ba0 + 0x20) == param_1) {
      return;
    }
    *(int *)(DAT_08006ba0 + 0x20) = param_1;
    FUN_08002f00();
    if (param_1 == 0) {
      return;
    }
    uVar4 = *(uint *)(iVar1 + (param_1 + -1) * 4) | *(uint *)(iVar2 + 4);
  }
  else {
    if (*DAT_08006ba4 == '\x01') {
      piVar3 = DAT_08006bac;
    }
    else {
      piVar3 = DAT_08006ba8;
    }
    iVar5 = *piVar3;
    FUN_08002f00();
    uVar4 = (*(uint *)(iVar1 + iVar5 * 4) | *(uint *)(iVar2 + 4)) & 0xfffffff7 | 0x10;
  }
  *(uint *)(iVar2 + 4) = uVar4;
  return;
}


