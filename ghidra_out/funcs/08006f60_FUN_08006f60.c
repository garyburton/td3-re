// 08006f60 FUN_08006f60

uint FUN_08006f60(void)

{
  return (*(int *)(DAT_08006f80 + 4) * 0x10 + (uint)*DAT_08006f84 * 8 + *(int *)(DAT_08006f88 + 4))
         * 0x40 & 0xffff;
}


