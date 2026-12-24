// 08006e08 FUN_08006e08

void FUN_08006e08(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = DAT_08006e88;
  iVar3 = DAT_08006e84;
  if ((((*(int *)(DAT_08006e70 + 8) != 0) && (*DAT_08006e74 != 0)) && (*DAT_08006e78 == '\0')) &&
     (*DAT_08006e7c == '\x03')) {
    if (*DAT_08006e80 == 0) {
      uVar2 = 0;
      do {
        *(undefined1 *)(iVar1 + uVar2) = *(undefined1 *)(iVar3 + uVar2);
        uVar2 = uVar2 + 1;
      } while (uVar2 < 0x38);
    }
    else {
      *DAT_08006e70 = 0xffff;
    }
    iVar3 = FUN_08004c90(*(undefined4 *)(DAT_08006e90 + 4),*DAT_08006e94,
                         *(undefined4 *)(DAT_08006e8c + 4));
    if (iVar3 == 0) {
      uVar4 = FUN_08006f60();
      FUN_08003b06(uVar4,DAT_08006e84,0x38);
      return;
    }
  }
  return;
}


