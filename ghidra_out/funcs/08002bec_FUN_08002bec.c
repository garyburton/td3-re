// 08002bec FUN_08002bec

void FUN_08002bec(void)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_40 [20];
  int local_2c;
  int local_28;
  uint local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined1 local_17;
  undefined4 local_14;
  int local_10;
  
  FUN_0800b9b4(0x500);
  FUN_0800b108(0);
  iVar1 = DAT_08002c50;
  local_17 = 0;
  local_20 = DAT_08002c4c;
  local_18 = 1;
  local_1c = 0x400;
  iVar2 = DAT_08002c50 >> 0x16;
  local_24 = local_24 & 0xffffff00;
  local_14 = 0x18;
  local_10 = iVar2 << 4;
  local_2c = DAT_08002c50;
  local_28 = iVar2;
  FUN_08002b0c(auStack_40,&local_20,0x14);
  FUN_0800b138(0,iVar1,iVar2,local_24);
  FUN_0800b0f0(0);
  FUN_0800b1b8(0);
  return;
}


