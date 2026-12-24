// 080076dc FUN_080076dc

void FUN_080076dc(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_080076f8;
  uVar2 = 0;
  do {
    *(uint *)(iVar1 + uVar2 * 4) = (uVar2 + 1) * 0xbf4;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 5);
  FUN_080033e0();
  return;
}


