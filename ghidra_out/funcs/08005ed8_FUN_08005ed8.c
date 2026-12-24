// 08005ed8 FUN_08005ed8

void FUN_08005ed8(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  puVar2 = DAT_08005f30;
  iVar1 = DAT_08005f2c;
  if ((((*DAT_08005f1c == 0) && (*DAT_08005f20 == 0)) && (*DAT_08005f24 == 0)) &&
     (*DAT_08005f28 == '\0')) {
    *(undefined4 *)(DAT_08005f2c + param_1 * 4) = 0;
    uVar3 = 0;
    *puVar2 = 0;
    do {
      if (*(int *)(iVar1 + uVar3 * 4) == 1) {
        *puVar2 = 1;
        return;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 8);
  }
  return;
}


