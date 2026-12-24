// 08008764 FUN_08008764

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008764(void)

{
  _DAT_e000e014 = *DAT_080087a0 / 1000 - 1;
  if (_DAT_e000e014 < 0x1000000) {
    FUN_0800add4(0xffffffff,0xf);
    _DAT_e000e018 = 0;
    _DAT_e000e010 = 7;
    FUN_0800add4(0xffffffff,0);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


