// 0800a000 FUN_0800a000

void FUN_0800a000(undefined1 param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 auStack_30 [32];
  undefined4 local_10;
  undefined4 uStack_c;
  undefined1 uStack_8;
  undefined1 local_7;
  undefined2 uStack_6;
  
  if (param_2 == 0) {
    local_10 = DAT_0800a030;
    uStack_c = DAT_0800a034;
    uStack_6 = (undefined2)((uint)DAT_0800a038 >> 0x10);
    _uStack_8 = CONCAT11(param_1,(char)DAT_0800a038);
    uVar1 = FUN_08006868(&local_10,auStack_30,0xb);
    FUN_080099c0(auStack_30,uVar1);
  }
  return;
}


