// 0800adf4 FUN_0800adf4

void FUN_0800adf4(void)

{
  DataSynchronizationBarrier(0xf);
  *DAT_0800ae10 = *DAT_0800ae10 & 0x700 | DAT_0800ae14;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


