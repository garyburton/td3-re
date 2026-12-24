// 08003f9c FUN_08003f9c

void FUN_08003f9c(uint param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  iVar3 = DAT_08003ffc;
  iVar2 = DAT_08003ff8;
  iVar5 = *(int *)(DAT_08003ff8 + 8);
  *(uint *)(DAT_08003ff8 + 0x18) = (uint)(iVar5 != 0);
  *(char *)(iVar3 + iVar5) = (char)param_1;
  uVar6 = iVar5 + 1;
  *(uint *)(iVar2 + 8) = uVar6;
  if (uVar6 == 0x7f) {
    *(undefined4 *)(iVar2 + 8) = 0x7e;
  }
  else {
    if (*(char *)(DAT_08004000 + 1) == '\x03') {
      cVar1 = *(char *)(DAT_08004000 + 0x14);
    }
    else {
      cVar1 = *(char *)(iVar2 + 4);
    }
    uVar4 = 0;
    if (cVar1 == '\0') {
      for (; uVar4 < uVar6; uVar4 = uVar4 + 1) {
        if (*(byte *)(iVar3 + uVar4) < param_1) {
          param_1 = (uint)*(byte *)(iVar3 + uVar4);
        }
      }
      return;
    }
    if (cVar1 == '\x01') {
      for (uVar4 = 0; uVar4 < uVar6; uVar4 = uVar4 + 1) {
        if (param_1 < *(byte *)(iVar3 + uVar4)) {
          param_1 = (uint)*(byte *)(iVar3 + uVar4);
        }
      }
      return;
    }
  }
  return;
}


