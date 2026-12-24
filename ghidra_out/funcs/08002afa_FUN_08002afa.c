// 08002afa FUN_08002afa

void FUN_08002afa(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_08002b04;
  iVar3 = DAT_08002b00;
  uVar2 = 1;
  iVar4 = DAT_08002b00 + -0x7c;
  *(int *)(DAT_08002b00 + 0x60) = DAT_08002b00;
  *(int *)(iVar3 + 100) = iVar4;
  iVar3 = 0x37;
  while (0 < iVar3) {
    *(uint *)(iVar4 + (iVar3 + -1) * 4) = uVar2 + (uVar2 >> 0x10);
    uVar2 = uVar2 * DAT_08002b08 + iVar1;
    iVar3 = iVar3 + -1;
  }
  return;
}


