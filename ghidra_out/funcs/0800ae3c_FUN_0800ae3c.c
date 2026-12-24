// 0800ae3c FUN_0800ae3c

void FUN_0800ae3c(int param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = DAT_0800ae74;
  uVar2 = param_2 * 0x100000 - 0x100000;
  if (param_1 == 1) {
    puVar1 = DAT_0800ae74 + -3;
    *puVar1 = *puVar1 & 0xff0fffff;
    uVar2 = uVar2 & 0xf00000;
  }
  else {
    if (param_1 != 2) {
      return;
    }
    *DAT_0800ae74 = *DAT_0800ae74 & 0xffcfffff;
    uVar2 = uVar2 & 0x300000;
  }
  *puVar1 = uVar2 | *puVar1;
  return;
}


