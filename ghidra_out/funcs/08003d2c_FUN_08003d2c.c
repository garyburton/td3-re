// 08003d2c FUN_08003d2c

void FUN_08003d2c(void)

{
  undefined4 *puVar1;
  
  if (*DAT_08003d8c != 0) {
    FUN_080081ac(0);
  }
  puVar1 = DAT_08003d94;
  *DAT_08003d90 = 0;
  *puVar1 = 2;
  *DAT_08003d98 = 0;
  *DAT_08003d9c = 0;
  FUN_08003800();
  FUN_0800aa18(0,*DAT_08003da0 & 0x7f,(*DAT_08003da0 & 0x7fff) >> 7);
  FUN_0800aa18(1,*DAT_08003da4 & 0x7f,(*DAT_08003da4 & 0x7fff) >> 7);
  FUN_0800aa18(2,*DAT_08003da8 & 0x7f,(*DAT_08003da8 & 0x7fff) >> 7);
  return;
}


