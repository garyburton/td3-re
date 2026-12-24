// 08003098 FUN_08003098

void FUN_08003098(void)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  uVar6 = *(uint *)(DAT_080030f4 + 0x18);
  if ((uVar6 == 1) && (*(char *)(DAT_080030f4 + 1) == '\x04')) {
    *(undefined4 *)(DAT_080030f4 + 0x20) = 1;
    return;
  }
  uVar2 = 0;
  iVar5 = DAT_080030f4 + 0x24;
  do {
    puVar3 = (undefined4 *)(iVar5 + uVar2 * 0x10);
    *puVar3 = 0;
    puVar3[1] = uVar2;
    *(undefined1 *)(puVar3 + 2) = 0;
    uVar2 = uVar2 + 1;
    puVar3[3] = 0;
    iVar1 = DAT_080030f8;
  } while (uVar2 < 0x10);
  if (uVar6 < 2) {
    *(undefined4 *)(DAT_080030f8 + 8) = 0;
    return;
  }
  for (uVar2 = 0; uVar2 < uVar6 - 1; uVar2 = uVar2 + 1) {
    iVar4 = iVar5 + uVar2 * 0x10;
    *(int *)(iVar4 + 0xc) = iVar4 + 0x10;
  }
  *(undefined4 *)(iVar5 + uVar2 * 0x10 + 0xc) = 0;
  *(int *)(iVar1 + 8) = iVar5;
  return;
}


