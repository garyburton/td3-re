// 08006594 FUN_08006594

void FUN_08006594(char param_1,uint param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  uint *puVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  
  bVar5 = param_1 - 0xc;
  *(undefined4 *)(DAT_08006614 + 0xc) = 0;
  puVar2 = DAT_0800661c;
  iVar1 = DAT_08006618;
  uVar9 = (uint)bVar5;
  if (*(uint *)(DAT_08006618 + 0x28) < param_2) {
    *DAT_0800661c = 1;
  }
  else {
    *DAT_08006620 = 8;
    *puVar2 = 0;
  }
  piVar3 = DAT_08006624;
  if (*(int *)(iVar1 + 0x14) == 1) {
    FUN_0800427c(0x19);
  }
  else if (*DAT_08006624 == 0) {
    *(undefined4 *)(iVar1 + 0x20) = 0;
    if (((*(int *)(iVar1 + 0x14) == 0) && ((int)(DAT_08006620[-2] << 0x1a) < 0)) &&
       (*DAT_08006628 == '\0')) {
      *(undefined4 *)(iVar1 + 0x20) = 1;
    }
    FUN_080041d4();
  }
  else {
    FUN_0800427c(0x23);
    *piVar3 = 0;
  }
  FUN_0800706c(uVar9 - 0xc);
  FUN_080070ac();
  FUN_08007610(uVar9);
  piVar3 = DAT_08006ca0;
  puVar4 = DAT_08006c9c;
  iVar1 = DAT_08006c98;
  if (*DAT_08006c94 == '\x01') {
    uVar6 = (uint)*(byte *)(DAT_08006c98 + 0x32);
    uVar8 = *DAT_08006c9c;
    if (uVar8 < uVar6) {
      if (0x2f < uVar9) {
        bVar5 = 0xb0;
      }
      if (*DAT_08006ca0 != 0) {
        while (uVar6 = uVar6 - 1, uVar8 < uVar6) {
          *(undefined1 *)(iVar1 + uVar6 + 1) = *(undefined1 *)(iVar1 + uVar6);
        }
      }
      iVar7 = iVar1 + uVar8;
      *(byte *)(iVar7 + 1) = bVar5;
      if (*DAT_08006ca4 < param_2) {
        *(undefined1 *)(iVar7 + 0x11) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x11) = 0;
      }
      if (uVar8 == 0) {
        *(undefined1 *)(iVar1 + 0x21) = 0;
      }
      else if (*DAT_08006ca8 == 0) {
        *(undefined1 *)(iVar7 + 0x20) = 0;
      }
      else {
        *(undefined1 *)(iVar7 + 0x20) = 1;
      }
      *(undefined1 *)(iVar7 + 0x21) = 0;
      puVar2 = DAT_08006cac;
      *puVar4 = uVar8 + 1;
      *puVar2 = 1;
      *piVar3 = 1;
    }
  }
  return;
}


