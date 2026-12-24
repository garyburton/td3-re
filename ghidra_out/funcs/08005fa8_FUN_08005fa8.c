// 08005fa8 FUN_08005fa8

void FUN_08005fa8(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08005fc8;
  *DAT_08005fc8 = 0x4000;
  DAT_08005fc8[-4] = 0x1000;
  *puVar1 = 0x1000;
  return;
}


