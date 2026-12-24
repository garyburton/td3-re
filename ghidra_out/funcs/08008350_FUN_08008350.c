// 08008350 FUN_08008350

undefined8 FUN_08008350(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  undefined4 uVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 uStack_12;
  undefined4 local_10;
  uint local_c;
  
  local_14 = (undefined2)param_2;
  uStack_12 = (undefined2)((uint)param_2 >> 0x10);
  local_18 = (undefined2)param_1;
  local_16 = (undefined2)((uint)param_1 >> 0x10);
  local_10 = param_3;
  local_c = param_4;
  FUN_0800b9b4(0x610);
  uVar1 = DAT_080083a8;
  FUN_0800be44(DAT_080083a8);
  local_18 = 0;
  local_16 = 0;
  local_14 = 0;
  local_10 = 0x419f;
  local_c = local_c & 0xff000000;
  FUN_0800bf24(uVar1,&local_18);
  FUN_0800c0f0(uVar1,1);
  FUN_0800b5e8(0x500);
  FUN_0800b568(0x14,0);
  FUN_0800bf06(uVar1);
  return CONCAT26(uStack_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}


