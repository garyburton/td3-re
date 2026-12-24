// 0800ba08 FUN_0800ba08

void FUN_0800ba08(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800ba30;
  *(uint *)(DAT_0800ba30 + 4) = *(uint *)(DAT_0800ba30 + 4) & 0xff3fffff;
  *(uint *)(iVar1 + 0x30) = *(uint *)(iVar1 + 0x30) & 0xbfffffff;
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) | param_1 & 0xbfffffff;
  *(uint *)(iVar1 + 0x30) = *(uint *)(iVar1 + 0x30) | param_1 & 0x40000000;
  return;
}


