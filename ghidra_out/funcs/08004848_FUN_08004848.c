// 08004848 FUN_08004848

bool FUN_08004848(uint param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 extraout_r1;
  uint uVar3;
  int extraout_r2;
  uint extraout_r3;
  undefined4 *puVar4;
  
  puVar1 = DAT_08004890;
  uVar3 = 0;
  puVar4 = DAT_08004890 + 4;
  do {
    if ((int)(param_1 << 0x18) < 0) {
      *puVar1 = 0x800;
    }
    else {
      *puVar4 = 0x800;
    }
    FUN_080049ec(2,param_2,uVar3,(param_1 & 0x7f) << 1);
    *puVar1 = 0x400;
    FUN_080049ec(0x10);
    *puVar4 = 0x400;
    FUN_080049ec(9);
    uVar3 = extraout_r2 + 1;
    param_1 = extraout_r3;
    param_2 = extraout_r1;
  } while (uVar3 < 8);
  iVar2 = FUN_0800492c();
  return iVar2 != 0;
}


