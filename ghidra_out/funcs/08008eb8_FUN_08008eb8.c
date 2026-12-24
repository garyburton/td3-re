// 08008eb8 FUN_08008eb8

void FUN_08008eb8(void)

{
  undefined4 uVar1;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined4 local_20;
  undefined2 local_1c;
  undefined1 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  FUN_0800b9b4(0x701);
  FUN_0800b9b4(0x512);
  uVar1 = DAT_08008f80;
  FUN_0800b432(DAT_08008f80,2,0,0x10);
  FUN_0800b47a(uVar1,0,3,0x10);
  FUN_0800b3dc(uVar1,1,0x10);
  uVar1 = DAT_08008f84;
  FUN_0800be44(DAT_08008f84);
  local_28 = 0x419f;
  local_20 = 0xffff;
  local_1c = 0;
  local_26 = 0;
  local_24 = 0;
  local_1a = 0;
  FUN_0800bf24(uVar1,&local_28);
  if (*(char *)(DAT_08008f88 + 0x47) == '\x01') {
    local_18 = 0;
  }
  else {
    local_18 = 2;
  }
  local_16 = 1;
  local_14 = 0;
  local_12 = 0;
  FUN_0800bfc4(uVar1,0,&local_18);
  FUN_0800bb1c(uVar1);
  FUN_0800c0f8(uVar1,2);
  FUN_0800b5e8(0x500);
  FUN_0800b568(0x10,2,1);
  FUN_0800c0f0(uVar1,2);
  FUN_0800bf06(uVar1);
  return;
}


