// 08002f00 FUN_08002f00

void FUN_08002f00(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = DAT_08002f20;
  iVar2 = DAT_08002f1c;
  uVar4 = 0;
  do {
    iVar1 = uVar4 * 4;
    uVar4 = uVar4 + 1;
    *(uint *)(iVar3 + 4) = *(uint *)(iVar3 + 4) & ~*(uint *)(iVar2 + iVar1);
  } while (uVar4 < 0xd);
  return;
}


