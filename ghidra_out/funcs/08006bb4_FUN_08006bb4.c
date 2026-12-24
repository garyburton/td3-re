// 08006bb4 FUN_08006bb4

void FUN_08006bb4(uint param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  puVar1 = DAT_08006c0c;
  iVar2 = DAT_08006c08;
  uVar3 = (uint)*(byte *)(DAT_08006c08 + 0x32);
  uVar4 = *DAT_08006c0c;
  if (uVar4 < uVar3) {
    if (*DAT_08006c10 != 0) {
      while (uVar3 = uVar3 - 1, uVar4 < uVar3) {
        *(undefined1 *)(iVar2 + uVar3 + 1) = *(undefined1 *)(iVar2 + uVar3);
      }
    }
    if ((param_1 != 0) && (param_1 % 0xc == 0)) {
      param_1 = param_1 | 0x80;
    }
    iVar2 = iVar2 + uVar4;
    *(char *)(iVar2 + 1) = (char)param_1 + *(char *)(DAT_08006c14 + 8) * '\f';
    *(undefined1 *)(iVar2 + 0x11) = 0;
    *(undefined1 *)(iVar2 + 0x21) = 0;
    *puVar1 = uVar4 + 1;
  }
  return;
}


