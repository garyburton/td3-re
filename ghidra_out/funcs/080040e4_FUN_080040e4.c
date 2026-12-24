// 080040e4 FUN_080040e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080040e4(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_0800b9b4(0x511);
  FUN_0800b9b4(0x512);
  FUN_0800b9b4(0x513);
  FUN_08004384();
  iVar1 = DAT_080041a4;
  FUN_0800b432(DAT_080041a4,1,1,0x8000);
  FUN_0800b47a(iVar1,1,0,0x8000);
  puVar2 = (undefined4 *)(DAT_080041a4 + 0x18);
  *puVar2 = 0x8000;
  FUN_0800b432(iVar1,1,1,0x20);
  FUN_0800b47a(iVar1,0,3,0x20);
  *(undefined4 *)(DAT_080041a4 + 0x28) = 0x20;
  FUN_0800b432(iVar1,1,1,8);
  FUN_0800b47a(iVar1,0,3,8);
  *puVar2 = 8;
  FUN_0800b432(iVar1,1,1,0x200);
  FUN_0800b47a(iVar1,0,3,0x200);
  *puVar2 = 0x200;
  FUN_0800b432(0x48000000,1,1,8);
  FUN_0800b47a(0x48000000,0,3,8);
  _DAT_48000028 = 8;
  return;
}


