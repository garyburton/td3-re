// 0800af20 FUN_0800af20

void FUN_0800af20(uint param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint *puVar2;
  
  if (param_1 < 6) {
    uVar1 = *DAT_0800af84;
    puVar2 = DAT_0800af84;
  }
  else if (param_1 < 0xc) {
    puVar2 = DAT_0800af84 + -1;
    uVar1 = *puVar2;
    param_1 = param_1 - 6;
  }
  else {
    if (0xf < param_1) goto LAB_0800af58;
    puVar2 = DAT_0800af84 + -2;
    uVar1 = *puVar2;
    param_1 = param_1 - 0xc;
  }
  *puVar2 = param_2 << (param_1 * 5 & 0xff) | uVar1 & ~(0x1f << (param_1 * 5 & 0xff));
LAB_0800af58:
  if (param_2 < 10) {
    puVar2 = DAT_0800af84 + -9;
    uVar1 = *puVar2;
  }
  else {
    if (0x12 < param_2) {
      return;
    }
    puVar2 = DAT_0800af84 + -10;
    uVar1 = *puVar2;
    param_2 = param_2 - 10;
  }
  *puVar2 = param_3 << (param_2 * 3 & 0xff) | uVar1 & ~(7 << (param_2 * 3 & 0xff));
  return;
}


