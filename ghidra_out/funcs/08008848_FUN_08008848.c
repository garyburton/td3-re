// 08008848 FUN_08008848

void FUN_08008848(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (*(int *)(DAT_08008864 + 0x10) == 0) {
    return;
  }
  *(undefined4 *)(DAT_08008864 + 0x10) = 0;
  FUN_080039fc();
  if ((*(int *)(DAT_08007278 + 4) == 0) ||
     (iVar2 = *(int *)(DAT_08007278 + 4) + -1, *(int *)(DAT_08007278 + 4) = iVar2,
     puVar1 = DAT_0800727c, iVar2 != 0)) {
    return;
  }
  *DAT_0800727c = 0;
  *(undefined4 *)(puVar1 + 0x1c) = 0;
  if (*DAT_08007280 == '\0') {
    uVar3 = 2;
  }
  else {
    uVar3 = 0;
  }
  FUN_080074f0(uVar3);
  FUN_08006644();
  return;
}


