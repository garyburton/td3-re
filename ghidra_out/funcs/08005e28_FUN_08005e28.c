// 08005e28 FUN_08005e28

void FUN_08005e28(undefined1 param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = DAT_08005e64;
  if (*DAT_08005e60 == 0) {
    *(undefined1 *)(DAT_08005e64 + 0x10) = param_1;
  }
  else {
    piVar2 = (int *)(DAT_08005e64 + 0x14);
    *(undefined1 *)(DAT_08005e64 + 0x24) = param_1;
    if (*piVar2 == 0) {
      *piVar2 = 1;
      *(undefined4 *)(iVar1 + 0x1c) = *(undefined4 *)(iVar1 + 8);
      *(undefined4 *)(iVar1 + 0x20) = *(undefined4 *)(iVar1 + 0xc);
    }
  }
  iVar1 = DAT_08005e6c;
  if (*DAT_08005e68 == '\0') {
    *(undefined4 *)(DAT_08005e6c + 0x20) = 1;
    *DAT_08005e70 = 0;
  }
  *(undefined1 *)(iVar1 + 1) = param_1;
  return;
}


