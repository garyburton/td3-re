// 0800b354 FUN_0800b354

void FUN_0800b354(uint *param_1)

{
  undefined4 uVar1;
  
  FUN_0800b9b4(0x512);
  FUN_0800b9b4(0x60e);
  uVar1 = DAT_0800b3d8;
  FUN_0800b3dc(DAT_0800b3d8,0,0x40);
  FUN_0800b3dc(uVar1,0,0x80);
  FUN_0800b432(uVar1,2,1,0x40);
  FUN_0800b47a(uVar1,0,1,0x40);
  FUN_0800b432(uVar1,2,1,0x80);
  FUN_0800b47a(uVar1,0,1,0x80);
  FUN_0800c1c4(param_1);
  FUN_0800c164(param_1,0x7a12);
  FUN_0800c224(param_1,4);
  FUN_0800c234(param_1,8);
  *param_1 = *param_1 | 1;
  return;
}


