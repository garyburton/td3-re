// 08009a00 FUN_08009a00

void FUN_08009a00(undefined4 param_1,undefined4 *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 *unaff_r4;
  uint unaff_r5;
  undefined4 *unaff_r6;
  undefined4 *unaff_r7;
  undefined4 unaff_r8;
  
  while (unaff_r5 = unaff_r5 - 0x40, 0x40 < unaff_r5) {
    uVar1 = 0;
    do {
      uVar2 = *unaff_r4;
      unaff_r4 = unaff_r4 + 1;
      uVar1 = uVar1 + 4;
      *param_2 = uVar2;
      param_2 = param_2 + 1;
    } while (uVar1 < 0x40);
    FUN_08009a3c();
    FUN_0800c8b0(*unaff_r6,0x81,DAT_08009a30,0x40);
    *unaff_r7 = unaff_r8;
    param_2 = DAT_08009a30;
  }
  if (unaff_r5 != 0) {
    for (uVar1 = 0; uVar1 < unaff_r5; uVar1 = uVar1 + 4) {
      uVar2 = *unaff_r4;
      unaff_r4 = unaff_r4 + 1;
      *param_2 = uVar2;
      param_2 = param_2 + 1;
    }
    FUN_08009a3c();
    FUN_0800c8b0(*unaff_r6,0x81,DAT_08009a30,unaff_r5);
    *unaff_r7 = unaff_r8;
  }
  return;
}


