// 0800ae18 FUN_0800ae18

void FUN_0800ae18(void)

{
  uint *puVar1;
  
  puVar1 = DAT_0800ae38;
  *DAT_0800ae38 = *DAT_0800ae38 | 8;
  do {
  } while ((int)(*puVar1 << 0x1c) < 0);
  *puVar1 = *puVar1 | 4;
  do {
  } while ((int)(*puVar1 << 0x1d) < 0);
  return;
}


