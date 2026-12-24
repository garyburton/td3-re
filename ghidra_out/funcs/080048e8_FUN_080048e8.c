// 080048e8 FUN_080048e8

void FUN_080048e8(void)

{
  undefined4 extraout_r2;
  undefined4 *extraout_r3;
  
  *DAT_0800490c = 0x800;
  DAT_0800490c[-4] = 0x400;
  FUN_080049ec(3);
  *extraout_r3 = extraout_r2;
  FUN_080049ec(9);
  return;
}


