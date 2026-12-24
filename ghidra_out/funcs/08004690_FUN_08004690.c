// 08004690 FUN_08004690

void FUN_08004690(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_0800b9b4(0x512);
  iVar1 = DAT_080046dc;
  FUN_0800b432(DAT_080046dc,1,0,0x400);
  FUN_0800b47a(iVar1,1,3,0x400);
  FUN_0800b432(iVar1,1,0,0x800);
  FUN_0800b47a(iVar1,1,3,0x800);
  puVar2 = (undefined4 *)(DAT_080046dc + 0x18);
  *puVar2 = 0x400;
  *puVar2 = 0x800;
  return;
}


