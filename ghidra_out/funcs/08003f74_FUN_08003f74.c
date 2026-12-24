// 08003f74 FUN_08003f74

void FUN_08003f74(uint param_1)

{
  if (*DAT_08003f94 != '\0') {
    if (0x7f < param_1) {
      param_1 = 0x7f;
    }
    *DAT_08003f98 = (param_1 * 0x1a3f) / 0x7f;
  }
  return;
}


