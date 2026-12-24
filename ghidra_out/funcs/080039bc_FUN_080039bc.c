// 080039bc FUN_080039bc

void FUN_080039bc(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = FUN_08009648();
  FUN_08003ae8(uVar2,DAT_080039f8,0xfd);
  iVar1 = DAT_080039f8;
  if (0xfa < *(byte *)(DAT_080039f8 + 0xfa)) {
    *(undefined1 *)(DAT_080039f8 + 0xfa) = 0xfa;
  }
  for (uVar3 = 0; uVar3 < *(byte *)(iVar1 + 0xfa); uVar3 = uVar3 + 1) {
    if (0xc0 < (*(byte *)(iVar1 + uVar3) & 0xf0)) {
      *(undefined1 *)(iVar1 + uVar3) = 0;
    }
  }
  return;
}


