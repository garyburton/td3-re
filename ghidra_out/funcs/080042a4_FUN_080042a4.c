// 080042a4 FUN_080042a4

int FUN_080042a4(void)

{
  return (*(byte *)(DAT_080042c4 + (uint)*DAT_080042c8) & 0xf |
         (*(uint *)(DAT_080042c0 + 4) & 0x3f) << 4) << 6;
}


