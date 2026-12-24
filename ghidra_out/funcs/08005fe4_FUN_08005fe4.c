// 08005fe4 FUN_08005fe4

void FUN_08005fe4(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08006004;
  *DAT_08006004 = 0x4000;
  *puVar1 = 0x1000;
  DAT_08006004[4] = 0x1000;
  return;
}


