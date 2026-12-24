// 08003920 FUN_08003920

void FUN_08003920(void)

{
  uint uVar1;
  
  uVar1 = (*(int *)(DAT_08003980 + 4) +
          *(int *)(DAT_0800397c + 4) * 0x10 + (uint)*(byte *)(DAT_08003980 + 0x10) * 8) * 0x40 &
          0xffff;
  if ((*DAT_08003978 < 2) && (*DAT_08003984 == 0)) {
    uVar1 = FUN_080042a4();
  }
  if (*DAT_08003988 != uVar1) {
    *DAT_08003988 = (ushort)uVar1;
    FUN_08003ae8(uVar1,DAT_0800398c,0x38);
    FUN_08006f10(DAT_0800398c);
    if (*DAT_08003990 == 0) {
      FUN_08008294();
      return;
    }
  }
  return;
}


