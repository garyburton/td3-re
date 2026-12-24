// 0800b1d0 FUN_0800b1d0

void FUN_0800b1d0(uint param_1,int param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  
  puVar1 = DAT_0800b234;
  *DAT_0800b234 = *DAT_0800b234 & ~param_1;
  puVar5 = puVar1 + 1;
  *puVar5 = *puVar5 & ~param_1;
  puVar3 = puVar1 + 2;
  *puVar3 = *puVar3 & ~param_1;
  puVar4 = puVar1 + 3;
  *puVar4 = *puVar4 & ~param_1;
  if (param_2 == 0) {
    *puVar1 = *puVar1 | param_1;
  }
  else if (param_2 == 1) {
    *puVar5 = *puVar5 | param_1;
  }
  if (param_3 == 0) {
    *puVar3 = *puVar3 | param_1;
    param_1 = *puVar4 & ~param_1;
  }
  else {
    if (param_3 == 1) {
      uVar2 = *puVar3 & ~param_1;
    }
    else {
      if (param_3 != 2) {
        return;
      }
      uVar2 = *puVar3 | param_1;
    }
    *puVar3 = uVar2;
    param_1 = *puVar4 | param_1;
  }
  *puVar4 = param_1;
  return;
}


