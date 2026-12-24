// 08003f28 FUN_08003f28

void FUN_08003f28(void)

{
  undefined2 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  puVar2 = DAT_08003f6c;
  puVar1 = DAT_08003f68;
  *DAT_08003f68 = 0x6a;
  *puVar2 = 0;
  iVar3 = DAT_08003f70;
  uVar4 = 0;
  do {
    uVar5 = uVar4 + 1;
    puVar1[uVar4 + 1] = *(undefined2 *)(iVar3 + uVar4 * 4);
    uVar4 = uVar5;
  } while (uVar5 < 5);
  FUN_08003b06(0x3100,DAT_08003f68,0xc);
  FUN_08003b06(0x3180,DAT_08003f68,0xc);
  FUN_080033e0();
  return;
}


