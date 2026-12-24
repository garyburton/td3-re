// 08003374 FUN_08003374

void FUN_08003374(int param_1)

{
  short *psVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  if (param_1 == 0) {
    uVar3 = 0x3100;
  }
  else {
    uVar3 = 0x3180;
  }
  FUN_08003ae8(uVar3,DAT_080033d8,0xc);
  iVar2 = DAT_080033dc;
  psVar1 = DAT_080033d8;
  if (*DAT_080033d8 == 0x6a) {
    uVar4 = 0;
    do {
      if (0x419f < (ushort)DAT_080033d8[uVar4 + 1]) {
        FUN_080076dc();
        return;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 5);
    uVar4 = 0;
    do {
      *(uint *)(iVar2 + uVar4 * 4) = (uint)(ushort)psVar1[uVar4 + 1];
      uVar4 = uVar4 + 1;
    } while (uVar4 < 5);
    FUN_080033e0();
  }
  else {
    FUN_080076dc();
  }
  FUN_08003ae8(0x3180,DAT_08003f20,0xc);
  if (*DAT_08003f20 != 0x6a) {
    *DAT_08003f24 = 1;
  }
  return;
}


