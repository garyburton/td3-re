// 08004f5c FUN_08004f5c

void FUN_08004f5c(uint param_1)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  
  puVar4 = (undefined1 *)(DAT_08004fcc + param_1 * 8);
  uVar2 = *(uint *)(puVar4 + 4);
  if (uVar2 < 500) {
    uVar2 = uVar2 + 1;
    *(uint *)(puVar4 + 4) = uVar2;
  }
  iVar3 = DAT_08004fd0;
  if (uVar2 == 1) {
    uVar1 = 2;
  }
  else {
    if (uVar2 == 2) {
      *puVar4 = 3;
      if (*(int *)(iVar3 + 0x28) == 0) {
        return;
      }
      FUN_0800aa18(4,param_1 & 0xff,1);
      *(uint *)(iVar3 + 0x2c) = param_1;
      *puVar4 = 7;
      iVar3 = *(int *)(iVar3 + 0x2c);
      if (((iVar3 == 0) || (iVar3 == 0x16)) || (iVar3 == 0x17)) {
        *DAT_08004fd4 = 0x20;
        return;
      }
      return;
    }
    if (uVar2 != 300) {
      if (uVar2 == 0x15e) {
        *puVar4 = 7;
        return;
      }
      return;
    }
    uVar1 = 5;
  }
  *puVar4 = uVar1;
  return;
}


