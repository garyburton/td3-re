// 08004818 FUN_08004818

void FUN_08004818(void)

{
  undefined4 *extraout_r2;
  undefined4 extraout_r3;
  
  *DAT_08004844 = 0x800;
  FUN_080049ec(2);
  DAT_08004844[-4] = 0x400;
  FUN_080049ec(0x10);
  *extraout_r2 = extraout_r3;
  FUN_080049ec(0x11);
  return;
}


