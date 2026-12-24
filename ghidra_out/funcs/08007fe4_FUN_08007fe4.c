// 08007fe4 FUN_08007fe4

void FUN_08007fe4(void)

{
  uint uVar1;
  
  if (*(int *)(DAT_08008000 + 0x10) == 0) {
    return;
  }
  uVar1 = *(uint *)(DAT_08008000 + 0xc) ^ 1;
  *(uint *)(DAT_08008000 + 0xc) = uVar1;
  if (uVar1 == 0) {
    FUN_08007ce4();
    return;
  }
  FUN_08007ca4();
  return;
}


