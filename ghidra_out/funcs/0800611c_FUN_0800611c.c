// 0800611c FUN_0800611c

void FUN_0800611c(void)

{
  int iVar1;
  
  if (((*DAT_08006158 != 0) || (*DAT_0800615c == 0)) || (*DAT_08006160 != '\0')) {
    return;
  }
  if (*DAT_08006164 == 0) {
    *DAT_08006164 = 1;
    *DAT_08006168 = 1;
    *DAT_0800616c = 0;
    iVar1 = DAT_08003db8;
    *(undefined1 *)(DAT_08003db8 + 2) = 2;
    *(undefined4 *)(iVar1 + 0x18) = 0x96;
    *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar1 + 4);
    return;
  }
  *DAT_08006164 = 0;
  FUN_08003e40();
  return;
}


