// 080083ac FUN_080083ac

void FUN_080083ac(void)

{
  if (*(char *)(DAT_080083d0 + 8) == '\x04') {
    if (*DAT_080083d4 == 0) {
      FUN_08005f58();
    }
    else {
      FUN_08009350();
    }
    *DAT_080083d8 = 0;
  }
  return;
}


