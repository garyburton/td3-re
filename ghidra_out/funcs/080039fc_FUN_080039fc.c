// 080039fc FUN_080039fc

void FUN_080039fc(void)

{
  if ((*DAT_08003a18 == '\0') && (*(int *)(DAT_08003a1c + 4) != 0)) {
    *(undefined4 *)(DAT_08003a1c + 4) = 0;
    FUN_08003a84(DAT_08003a20);
    return;
  }
  return;
}


