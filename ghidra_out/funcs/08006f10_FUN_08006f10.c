// 08006f10 FUN_08006f10

void FUN_08006f10(int param_1)

{
  int iVar1;
  uint uVar2;
  
  if (1 < *(byte *)(param_1 + 0x31)) {
    *(undefined1 *)(param_1 + 0x31) = 0;
  }
  if ((0x10 < *(byte *)(param_1 + 0x32)) || (*(byte *)(param_1 + 0x32) == 0)) {
    *(undefined1 *)(param_1 + 0x32) = 0x10;
  }
  uVar2 = 0;
  do {
    iVar1 = param_1 + uVar2;
    if (0x24 < (*(byte *)(iVar1 + 1) & 0x7f) - 0xc) {
      *(undefined1 *)(iVar1 + 1) = 0x18;
    }
    if (1 < *(byte *)(iVar1 + 0x11)) {
      *(undefined1 *)(iVar1 + 0x11) = 0;
    }
    if (1 < *(byte *)(iVar1 + 0x21)) {
      *(undefined1 *)(iVar1 + 0x21) = 0;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x10);
  return;
}


