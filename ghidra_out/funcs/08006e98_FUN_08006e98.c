// 08006e98 FUN_08006e98

void FUN_08006e98(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  
  iVar1 = DAT_08006f08;
  uVar2 = *DAT_08006f04 % 10000;
  do {
    bVar6 = uVar2 != 0;
    uVar2 = uVar2 - 1;
  } while (bVar6);
  uVar2 = 0;
  do {
    uVar5 = 0;
    do {
      uVar4 = 0;
      do {
        *(uint *)(iVar1 + 4) = uVar2;
        FUN_0800692c();
        FUN_080096ec();
        FUN_080093a8();
        FUN_0800695c();
        FUN_08003b88();
        FUN_08003b06((uVar2 * 0x10 + uVar5 * 8 + uVar4) * 0x40,DAT_08006f0c,0x38);
        uVar4 = uVar4 + 1;
      } while (uVar4 < 8);
      uVar5 = uVar5 + 1;
    } while (uVar5 < 2);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  if (*DAT_080074e8 == '\0') {
    if (*DAT_080074ec == '\0') {
      uVar3 = 2;
      goto LAB_080074e2;
    }
  }
  else if (*DAT_080074ec != '\0') {
    uVar3 = 1;
    goto LAB_080074e2;
  }
  uVar3 = 0;
LAB_080074e2:
  FUN_080074f0(uVar3);
  return;
}


