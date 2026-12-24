// 08002e9c FUN_08002e9c

void FUN_08002e9c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  iVar3 = DAT_08002ec0;
  iVar2 = DAT_08002ebc;
  uVar4 = 0;
  do {
    iVar1 = uVar4 * 4;
    uVar4 = uVar4 + 1;
    uVar5 = *(uint *)(iVar3 + 4) & ~*(uint *)(iVar2 + iVar1);
    *(uint *)(iVar3 + 4) = uVar5;
  } while (uVar4 < 10);
  *(uint *)(iVar3 + 4) = uVar5 & 0xfffffc9f;
  return;
}


