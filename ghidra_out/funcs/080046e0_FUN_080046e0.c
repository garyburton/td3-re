// 080046e0 FUN_080046e0

void FUN_080046e0(void)

{
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  undefined4 *puVar1;
  
  puVar1 = DAT_0800470c;
  *DAT_0800470c = 0x800;
  *puVar1 = 0x400;
  FUN_080049ec(3);
  puVar1 = DAT_0800470c + 4;
  *puVar1 = extraout_r2;
  FUN_080049ec(3);
  *puVar1 = extraout_r3;
  FUN_080049ec(1);
  return;
}


