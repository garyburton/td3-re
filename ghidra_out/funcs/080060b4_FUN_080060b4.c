// 080060b4 FUN_080060b4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080060b4(undefined4 param_1,byte *param_2)

{
  byte bVar1;
  ushort uVar2;
  uint *puVar3;
  
  uVar2 = 0x3a;
  if ((*param_2 & 0x60) == 0) {
    bVar1 = param_2[1];
    if (bVar1 == 6) {
      puVar3 = _DAT_08006110;
      if (*(ushort *)(param_2 + 2) >> 8 == 0x21) {
        uVar2 = *(ushort *)(param_2 + 6);
        if (0x3a < uVar2) {
          uVar2 = 0x3a;
        }
        puVar3 = (uint *)((int)_DAT_08006110 + 9);
      }
    }
    else {
      if (bVar1 != 10) {
        if (bVar1 != 0xb) {
          return 0;
        }
        if ((*(ushort *)(param_2 + 2) & 0xff) == 0) {
          *_DAT_08006114 = (uint)(byte)*(ushort *)(param_2 + 2);
          return 0;
        }
        FUN_0800c68c();
        return 0;
      }
      uVar2 = 1;
      puVar3 = _DAT_08006114;
    }
    FUN_0800c5e8(param_1,puVar3,uVar2);
  }
  return 0;
}


