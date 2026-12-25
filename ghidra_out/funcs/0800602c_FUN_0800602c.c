// 0800602c FUN_0800602c

undefined4 FUN_0800602c(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_08006078;
  if (param_2 == 1) {
    if (param_3 == 1) {
      *(undefined4 *)(DAT_08006078 + 4) = 1;
      return 0;
    }
  }
  else if ((param_2 == 0) && (param_3 == 2)) {
    uVar2 = FUN_0800d030(param_1,2);
    *(undefined4 *)(iVar1 + 8) = uVar2;
    FUN_0800aae8(DAT_0800607c,*(undefined4 *)(iVar1 + 8));
    FUN_0800c7f0(param_1,2,DAT_0800607c,0x40);
    return 0;
  }
  FUN_0800c7f0(param_1,2,DAT_0800607c,0x40);
  return 2;
}


