// 08004ce8 FUN_08004ce8

void FUN_08004ce8(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_08004d0c;
  uVar3 = 0;
  do {
    *(undefined4 *)(iVar1 + uVar3 * 8 + 4) = 0;
    *(undefined1 *)(iVar1 + uVar3 * 8) = 0;
    iVar2 = DAT_08004d0c;
    uVar3 = uVar3 + 1;
  } while (uVar3 < 0x18);
  *(undefined4 *)(DAT_08004d0c + 0xe8) = 0;
  *(undefined4 *)(iVar2 + 0xf0) = 0;
  *(undefined4 *)(iVar2 + 0xec) = 0;
  *(undefined4 *)(iVar2 + 0xf4) = 0;
  return;
}


