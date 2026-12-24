// 08003268 FUN_08003268

void FUN_08003268(void)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  puVar1 = DAT_080032d0;
  uVar3 = *(uint *)(DAT_080032d0 + 0x1c);
  iVar2 = *(int *)(DAT_080032d0 + 0x24);
  if ((DAT_080032d4 < uVar3) && (iVar2 == 0x419f)) {
    *(undefined4 *)(DAT_080032d0 + 0x24) = 0;
    *(undefined4 *)(puVar1 + 0x28) = 3;
    *(uint *)(puVar1 + 0x18) = uVar3 / 0x419f;
    uVar4 = 10;
    iVar2 = 0;
  }
  else if ((uVar3 < DAT_080032d8) && (iVar2 == 0)) {
    *(undefined4 *)(DAT_080032d0 + 0x24) = 0xbe0;
    *puVar1 = 1;
    puVar1[1] = 0;
    *(undefined4 *)(puVar1 + 0xc) = 1;
    uVar4 = 10;
    iVar2 = 0xbe0;
  }
  else {
    if (*(int *)(DAT_080032d0 + 0x28) == 0) {
      FUN_080074f0(0);
      FUN_08009a70(0x65);
      iVar2 = DAT_08003e3c;
      *(undefined4 *)(DAT_08003e3c + 4) = 0;
      *(undefined4 *)(iVar2 + 0x14) = 0;
      return;
    }
    *(int *)(DAT_080032d0 + 0x28) = *(int *)(DAT_080032d0 + 0x28) + -1;
    uVar4 = 1;
  }
  FUN_08004344(iVar2,0x3f,uVar4);
  return;
}


