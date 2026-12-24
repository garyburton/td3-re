// 0800c164 FUN_0800c164

void FUN_0800c164(int *param_1,uint param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = 0;
  if ((int)param_1 + DAT_0800c1b8 == 0) {
    uVar2 = 2;
  }
  else {
    if ((int)param_1 + DAT_0800c1b8 != 0xf400) goto LAB_0800c182;
    uVar2 = 6;
  }
  iVar1 = FUN_0800b804(uVar2);
LAB_0800c182:
  if (*param_1 << 0x10 < 0) {
    param_2 = (iVar1 * 2 + (param_2 >> 1)) / param_2;
    uVar3 = param_2 & 7;
  }
  else {
    param_2 = (iVar1 + (param_2 >> 1)) / param_2;
    uVar3 = param_2 & 0xf;
  }
  param_1[3] = param_1[3] | param_2 & 0xfff0 | uVar3;
  return;
}


