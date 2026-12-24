// 08004894 FUN_08004894

void FUN_08004894(void)

{
  undefined4 extraout_r2;
  undefined4 *extraout_r3;
  
  *DAT_080048c0 = 0x800;
  FUN_080049ec(2);
  *extraout_r3 = 0x400;
  FUN_080049ec(0x10);
  DAT_080048c0[4] = extraout_r2;
  FUN_080049ec(0x11);
  return;
}


