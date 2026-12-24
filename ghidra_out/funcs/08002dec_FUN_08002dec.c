// 08002dec FUN_08002dec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08002dec(uint param_1,uint param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  if (*(int *)(DAT_08002e3c + 4) == 0) {
    iVar3 = DAT_08002e44;
  }
  else {
    iVar3 = DAT_08002e40;
  }
  iVar2 = FUN_08002a5c();
  uVar1 = (ushort)(1 << (param_2 & 0xff));
  if (_DAT_e000e018 * iVar2 - param_1 * ((uint)(_DAT_e000e018 * iVar2) / param_1) < 5) {
    *(ushort *)(iVar3 + 0x34) = *(ushort *)(iVar3 + 0x34) | uVar1;
  }
  else {
    if (param_2 != 0) {
      *(ushort *)(iVar3 + 0x34) = *(ushort *)(iVar3 + 0x34) & ~uVar1;
      return 0;
    }
    *(ushort *)(iVar3 + 0x34) = *(ushort *)(iVar3 + 0x34) | 1;
  }
  return 1;
}


