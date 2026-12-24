// 0800492c FUN_0800492c

undefined4 FUN_0800492c(void)

{
  int iVar1;
  undefined4 *extraout_r2;
  undefined4 *extraout_r2_00;
  uint uVar2;
  
  uVar2 = 0;
  FUN_080047f8();
  FUN_080049ec(2);
  *DAT_08004990 = 0x400;
  FUN_08004910();
  FUN_080049ec(8);
  do {
    iVar1 = DAT_08004990[-2] << 0x14;
    if (-1 < iVar1) {
      FUN_080049ec(8);
      FUN_08004808();
      *extraout_r2_00 = 0x400;
      FUN_080049ec(1);
      return 1;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x1c3);
  FUN_08004808(DAT_08004990 + -2,iVar1,DAT_08004990 + 4);
  *extraout_r2 = 0x400;
  FUN_080049ec(0x11);
  FUN_080048e8();
  return 0;
}


