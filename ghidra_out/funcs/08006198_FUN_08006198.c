// 08006198 FUN_08006198

void FUN_08006198(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_080061d8;
  if (0x17 < *(uint *)(DAT_080061d8 + 0xc)) {
    uVar2 = DAT_080061dc / *(uint *)(DAT_080061d8 + 8);
    *(undefined4 *)(DAT_080061d8 + 0xc) = 0;
    *(undefined4 *)(iVar1 + 8) = 0;
    *(uint *)(iVar1 + 0x20) = uVar2;
    if (*(int *)(iVar1 + 0x30) == 0) {
      if (uVar2 < 0x13f) {
        if (300 < uVar2) {
          *(undefined4 *)(iVar1 + 0x20) = 300;
          return;
        }
      }
      else {
        *(undefined4 *)(iVar1 + 0x30) = 1;
      }
      return;
    }
    if (uVar2 < 0x131) {
      *(undefined4 *)(iVar1 + 0x30) = 0;
    }
  }
  return;
}


