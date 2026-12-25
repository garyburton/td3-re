// 0800c9b8 FUN_0800c9b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c9b8(int param_1,byte *param_2,undefined4 param_3,uint param_4)

{
  undefined4 uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  uint uStack_18;
  
  uStack_18 = param_4;
  if ((*param_2 & 3) == 0) {
    uVar4 = (uint)(*(ushort *)(param_2 + 2) >> 8);
    if (3 < uVar4) {
      FUN_0800c870(param_1,0x80,param_3,param_4);
      FUN_0800c870(param_1,0);
      FUN_0800c414(param_1);
      return;
    }
    uVar1 = (**(code **)(_DAT_0800ca38 + uVar4 * 4 + -4))
                      (param_1,(char)*(ushort *)(param_2 + 2),&uStack_18);
    if ((uStack_18 & 0xffff) != 0) {
      uVar2 = (uint)*(ushort *)(param_2 + 6);
      if (uVar2 != 0) {
        uVar3 = (ushort)uStack_18;
        if (uVar2 <= (uStack_18 & 0xffff)) {
          uVar3 = *(ushort *)(param_2 + 6);
        }
        uStack_18 = CONCAT22(uStack_18._2_2_,uVar3);
        if ((uVar4 == 1) && (uVar2 == 0x40)) {
          uStack_18 = CONCAT22(uStack_18._2_2_,8);
        }
        FUN_0800c5e8(param_1,uVar1,uStack_18 & 0xffff);
      }
    }
  }
  else if ((*param_2 & 3) == 1) {
                    /* WARNING: Could not recover jumptable at 0x0800c9da. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x110))(param_1,param_2);
    return;
  }
  return;
}


