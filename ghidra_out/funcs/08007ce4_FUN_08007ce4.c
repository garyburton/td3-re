// 08007ce4 FUN_08007ce4

void FUN_08007ce4(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = DAT_08007d30;
  iVar1 = DAT_08007d2c;
  if (*(int *)(DAT_08007d2c + 0x10) == 0) {
    return;
  }
  if (*(int *)(DAT_08007d2c + 8) == 0) {
    if ((uint)*(byte *)(DAT_08007d30 + 0x31) != *(uint *)(DAT_08007d2c + 0x40)) {
      if (*(char *)(DAT_08007d34 + 0x44) == '\0') {
        FUN_08008258();
      }
      else {
        FUN_08008a38();
      }
      *(uint *)(iVar1 + 0x40) = (uint)*(byte *)(iVar2 + 0x31);
    }
    puVar3 = DAT_08007d38;
    *(undefined4 *)(iVar1 + 0x20) = *(undefined4 *)(iVar1 + 0x24);
    *puVar3 = 0;
  }
  FUN_08008004();
  return;
}


