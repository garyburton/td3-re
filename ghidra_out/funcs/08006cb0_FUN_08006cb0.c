// 08006cb0 FUN_08006cb0

void FUN_08006cb0(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08006cc0;
  uVar2 = 0;
  do {
    *(undefined1 *)(iVar1 + uVar2) = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x24);
  return;
}


