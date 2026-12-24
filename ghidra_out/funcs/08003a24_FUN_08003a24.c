// 08003a24 FUN_08003a24

void FUN_08003a24(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int extraout_r3;
  uint uVar3;
  uint uVar4;
  
  iVar2 = FUN_08004c90();
  if (iVar2 == 0) {
    uVar4 = (extraout_r3 * 0x10 + param_2 * 8 + param_3) * 0x40 & 0xffff;
    FUN_08003b06(uVar4,DAT_08003a7c,0x38);
    FUN_08003ae8(uVar4,DAT_08003a80,0x38);
    iVar1 = DAT_08003a80;
    iVar2 = DAT_08003a7c;
    uVar3 = 0;
    do {
      if (*(char *)(iVar1 + uVar3) != *(char *)(iVar2 + uVar3)) {
        FUN_08003b06(uVar4 + uVar3,iVar2 + uVar3,1);
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x38);
  }
  return;
}


