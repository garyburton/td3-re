// 08003144 FUN_08003144

void FUN_08003144(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined1 extraout_r3;
  
  iVar1 = DAT_080031ec;
  uVar3 = *(uint *)(DAT_080031ec + 0x10);
  if (param_1 == 0x62) {
    FUN_08009a70(99);
    FUN_080074f0(2);
    FUN_08004344(0x419f,0x3f,10);
    *(undefined4 *)(iVar1 + 0x10) = 0;
    *(undefined4 *)(iVar1 + 0xc) = 0;
    *(undefined4 *)(iVar1 + 0x24) = 0x419f;
    *(undefined4 *)(iVar1 + 0x28) = 3;
    return;
  }
  if (param_1 < 99) {
    if (param_1 == 10) {
      *(undefined4 *)(DAT_080031ec + 0x14) = 3;
      if (uVar3 == 0xd) {
        *(undefined4 *)(iVar1 + 0x14) = 0;
        FUN_08003434();
        if (*(int *)(iVar1 + 0xc) == 0) {
          FUN_08003268();
        }
        else {
          FUN_080032dc();
        }
      }
      goto LAB_080031e8;
    }
    if (param_1 == 0xd) {
      *(undefined4 *)(DAT_080031ec + 0x14) = 3;
      if (uVar3 != 0xc) goto LAB_080031e8;
      iVar2 = 0xd;
      goto LAB_0800317e;
    }
  }
  else {
    if (param_1 == 100) {
      FUN_080074f0(2);
      FUN_08009a70(0x65);
      iVar1 = DAT_08003e3c;
      *(undefined4 *)(DAT_08003e3c + 4) = 0;
      *(undefined4 *)(iVar1 + 0x14) = 0;
      return;
    }
    if (param_1 == 0xf7) {
      FUN_08009a70(0x61);
      FUN_080074f0(2);
      *(undefined4 *)(iVar1 + 0x10) = 0;
      *(undefined4 *)(iVar1 + 0xc) = 0;
      return;
    }
  }
  *(undefined4 *)(DAT_080031ec + 0x14) = 3;
  if (0xb < uVar3) {
    return;
  }
  iVar2 = FUN_08004c38();
  if (iVar2 != 0) {
    iVar2 = *(int *)(iVar1 + 0x10);
    *(undefined1 *)(DAT_080031f0 + iVar2) = extraout_r3;
    iVar2 = iVar2 + 1;
LAB_0800317e:
    *(int *)(iVar1 + 0x10) = iVar2;
    return;
  }
LAB_080031e8:
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return;
}


