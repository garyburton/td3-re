// 080074f0 FUN_080074f0

void FUN_080074f0(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_08007530;
  uVar2 = *(uint *)(DAT_08007530 + 4);
  if (*DAT_0800752c == '\0') {
    if (param_1 != 0) {
      if (param_1 != 1) goto LAB_08007518;
      goto LAB_0800750c;
    }
  }
  else {
    if (param_1 == 0) {
LAB_0800750c:
      uVar2 = uVar2 & 0xfffffffd | 1;
      goto LAB_0800751c;
    }
    if (param_1 != 1) {
LAB_08007518:
      uVar2 = uVar2 | 3;
      goto LAB_0800751c;
    }
  }
  uVar2 = uVar2 & 0xfffffffe | 2;
LAB_0800751c:
  *(uint *)(DAT_08007530 + 4) = uVar2;
  *(char *)(iVar1 + 1) = (char)param_1;
  return;
}


