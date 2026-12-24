// 0800478c FUN_0800478c

uint FUN_0800478c(int param_1)

{
  undefined4 *puVar1;
  undefined4 extraout_r1;
  undefined4 uVar2;
  undefined4 extraout_r1_00;
  uint uVar3;
  int extraout_r2;
  int *extraout_r3;
  uint uVar4;
  undefined4 *puVar5;
  
  uVar4 = 0;
  FUN_080047f8();
  puVar1 = DAT_080047f4;
  *DAT_080047f4 = 0x400;
  FUN_08004910();
  uVar3 = 0;
  puVar5 = DAT_080047f4 + 4;
  uVar2 = extraout_r1;
  do {
    *puVar1 = 0x400;
    FUN_080049ec(8,uVar2,uVar3);
    uVar4 = (uVar4 & 0x7f) * 2;
    if (*extraout_r3 << 0x14 < 0) {
      uVar4 = uVar4 + 1;
    }
    FUN_080049ec(8);
    *puVar5 = 0x400;
    FUN_080049ec(0x11);
    uVar3 = extraout_r2 + 1;
    uVar2 = extraout_r1_00;
  } while (uVar3 < 8);
  FUN_08004808();
  if (param_1 == 0) {
    FUN_08004894();
  }
  else {
    FUN_08004818();
  }
  return uVar4;
}


