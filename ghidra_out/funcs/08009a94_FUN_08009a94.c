// 08009a94 FUN_08009a94

void FUN_08009a94(void)

{
  undefined4 uVar1;
  undefined1 auStack_40 [20];
  undefined4 local_2c;
  undefined4 local_28;
  uint local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined1 local_17;
  undefined4 local_14;
  undefined4 local_10;
  
  FUN_0800b9b4(0x500);
  FUN_0800b108(2);
  uVar1 = DAT_08009af8;
  local_20 = DAT_08009af4;
  local_17 = 0;
  local_18 = 1;
  local_14 = 300;
  local_24 = local_24 & 0xffffff00;
  local_10 = 0x3000;
  local_2c = DAT_08009af8;
  local_1c = 0;
  local_28 = 0;
  FUN_08002b0c(auStack_40,&local_20,0x14);
  FUN_0800b138(2,uVar1,0,local_24);
  FUN_0800b0f0(2);
  FUN_0800b1b8(2);
  return;
}


