// 080075a0 FUN_080075a0

void FUN_080075a0(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  do {
    FUN_08005c08();
    FUN_080034d8(5);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 5);
  if (2 < *(byte *)(DAT_080075dc + 0x18)) {
    iVar1 = DAT_080075dc;
    if (2 < *(byte *)(DAT_080075dc + 0x68)) {
      iVar1 = FUN_080097a4();
    }
    if (2 < *(byte *)(iVar1 + 0x60)) {
      FUN_08004424();
    }
  }
  FUN_08004ce8();
  return;
}


