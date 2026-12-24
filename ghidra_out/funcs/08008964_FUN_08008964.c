// 08008964 FUN_08008964

void FUN_08008964(void)

{
  undefined4 uVar1;
  undefined4 local_30;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined4 local_18;
  undefined2 local_14;
  undefined1 local_12;
  
  if (*DAT_08008a30 != '\0') {
    FUN_0800b9b4(0x60b);
    FUN_0800b9b4(0x511);
    FUN_0800b432(0x48000000,2,1,0x100);
    FUN_0800b47a(0x48000000,0,3,0x100);
    FUN_0800b3dc(0x48000000,2,0x100);
    uVar1 = DAT_08008a34;
    FUN_0800be44(DAT_08008a34);
    local_20 = 0;
    local_18 = 0x1a3f;
    local_14 = 0;
    local_1e = 0;
    local_1c = 0;
    local_12 = 0;
    FUN_0800bf24(uVar1,&local_20);
    local_30 = 1;
    local_2c = 0;
    local_28 = 0;
    local_2a = 0;
    local_26 = 0;
    local_24 = 0;
    FUN_0800bb98(uVar1,0,&local_30);
    FUN_0800bdd6(uVar1,0,0xfbf);
    FUN_0800bd88(uVar1,0,0x60);
    FUN_0800bdf4(uVar1,0);
    FUN_0800c12c(uVar1,1);
    FUN_0800bb1c(uVar1);
    FUN_0800bf06(uVar1);
  }
  return;
}


