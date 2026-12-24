// 0800b108 FUN_0800b108

void FUN_0800b108(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0800b134;
  iVar2 = DAT_0800b134 + param_1 * 0x14;
  *(uint *)(iVar2 + 8) = *(uint *)(iVar2 + 8) & 0xfffffffe;
  *(undefined4 *)(iVar2 + 8) = 0;
  *(undefined4 *)(iVar2 + 0xc) = 0;
  *(undefined4 *)(iVar2 + 0x10) = 0;
  *(undefined4 *)(iVar2 + 0x14) = 0;
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) | 0xf << ((param_1 & 0x3f) << 2);
  return;
}


