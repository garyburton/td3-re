// 08002da4 FUN_08002da4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08002da4(uint param_1,uint param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  if (*(int *)(DAT_08002de0 + 4) == 0) {
    iVar3 = DAT_08002de8;
  }
  else {
    iVar3 = DAT_08002de4;
  }
  iVar2 = FUN_08002a5c();
  uVar1 = (ushort)(1 << (param_2 & 0xff));
  if (_DAT_e000e018 * iVar2 == param_1 * ((uint)(_DAT_e000e018 * iVar2) / param_1)) {
    *(ushort *)(iVar3 + 0x36) = *(ushort *)(iVar3 + 0x36) | uVar1;
    return;
  }
  *(ushort *)(iVar3 + 0x34) = *(ushort *)(iVar3 + 0x34) & ~uVar1;
  return;
}


