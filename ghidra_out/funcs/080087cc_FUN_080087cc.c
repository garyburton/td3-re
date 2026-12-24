// 080087cc FUN_080087cc

void FUN_080087cc(void)

{
  int *piVar1;
  byte *pbVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 extraout_r3;
  undefined4 unaff_r4;
  
  if (*(int *)(DAT_080087e0 + 8) == 0) {
    return;
  }
  *(undefined4 *)(DAT_080087e0 + 8) = 0;
  FUN_08002c54();
  FUN_08007908();
  FUN_0800798c();
  pbVar2 = DAT_080078cc;
  piVar1 = DAT_080078c8;
  if ((*DAT_080078c8 != 0) && (1 < *DAT_080078cc)) {
    return;
  }
  iVar5 = FUN_08002d60(*(undefined4 *)(DAT_080078cc + 0x10),2,0x32,extraout_r3,unaff_r4);
  iVar4 = DAT_080078d8;
  piVar3 = DAT_080078d0;
  if (iVar5 == 0) {
    return;
  }
  uVar6 = *(uint *)(pbVar2 + 0x10);
  if (uVar6 < 0x4a0) {
    *pbVar2 = 3;
    *DAT_080078d4 = 2;
    FUN_08002f00();
  }
  else {
    if (uVar6 < 0x7a0) {
      *pbVar2 = 2;
      FUN_08004e20();
      FUN_08002f00();
      goto LAB_080078a2;
    }
    if (0xaff < uVar6) {
      FUN_080034ac();
      *pbVar2 = 0;
      *(undefined4 *)(iVar4 + 0xc) = *(undefined4 *)(iVar4 + 8);
      goto LAB_080078a2;
    }
    FUN_080034ac();
    *pbVar2 = 1;
    *(undefined4 *)(iVar4 + 0xc) = *(undefined4 *)(iVar4 + 8);
  }
  if ((*piVar3 != 0) && (*piVar1 == 0)) {
    FUN_080041a8();
  }
LAB_080078a2:
  *DAT_080078dc = *DAT_080078dc & 0xfffffcff;
  *DAT_080078e0 = 0;
  *DAT_080078e4 = 2;
  *DAT_080078e8 = 0;
  *DAT_080078ec = 0;
  return;
}


