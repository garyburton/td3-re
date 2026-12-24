// 08007b7c FUN_08007b7c

void FUN_08007b7c(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  
  iVar2 = DAT_08007c14;
  iVar1 = DAT_08007c10;
  if ((*DAT_08007c04 == 0) && (*DAT_08007c08 == 0)) {
    if (*DAT_08007c0c == '\x01') {
      FUN_08002f00();
      uVar3 = *(byte *)(DAT_08007c1c + (uint)*DAT_08007c20) & 0xf;
      if (7 < uVar3) {
        uVar3 = uVar3 - 8;
      }
      if (*(int *)(iVar1 + 0xc) == 0) {
        uVar3 = *(uint *)(iVar1 + 4) & ~*(uint *)(iVar2 + uVar3 * 4);
      }
      else {
        uVar3 = *(uint *)(iVar2 + uVar3 * 4) | *(uint *)(iVar1 + 4);
      }
      *(uint *)(iVar1 + 4) = uVar3;
    }
    else if (*DAT_08007c18 == '\0') {
      piVar5 = DAT_08007c00;
      if (*DAT_08007c00 == 0) {
        piVar5 = DAT_08007c24;
      }
      FUN_08002f00();
      uVar4 = piVar5[3];
      for (uVar3 = piVar5[2]; uVar3 <= uVar4; uVar3 = uVar3 + 1) {
        *(uint *)(iVar1 + 4) = *(uint *)(iVar2 + uVar3 * 4) | *(uint *)(iVar1 + 4);
      }
      uVar3 = *(uint *)(DAT_08007b78 + *(int *)(DAT_08007b74 + 4) * 4);
      if (*(int *)(DAT_08007b70 + 0xc) == 0) {
        *(uint *)(DAT_08007b70 + 4) = *(uint *)(DAT_08007b70 + 4) & ~uVar3;
        return;
      }
      *(uint *)(DAT_08007b70 + 4) = uVar3 | *(uint *)(DAT_08007b70 + 4);
      return;
    }
  }
  return;
}


