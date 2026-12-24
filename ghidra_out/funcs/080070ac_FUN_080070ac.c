// 080070ac FUN_080070ac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080070ac(uint param_1)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar2 = DAT_0800712c;
  iVar1 = DAT_08007128;
  uVar4 = *(uint *)(DAT_08007128 + 0xc);
  _DAT_40000034 = *(uint *)(DAT_08007128 + 0x24);
  if (uVar4 < 0x2081) {
    if (uVar4 < 0x1f80) {
      if (uVar4 < 0x20) {
        uVar4 = *(uint *)(DAT_08007128 + 0x30);
      }
      else {
        uVar4 = (*(int *)(DAT_08007128 + 0x30) * (0x1f80 - uVar4)) / 0x1f60;
      }
      *(uint *)(DAT_08007128 + 0x10) = uVar4;
      if (uVar4 < _DAT_40000034) {
        param_1 = _DAT_40000034 - uVar4;
      }
      uVar4 = *puVar2;
      _DAT_40000034 = param_1;
      if (param_1 < uVar4) {
        _DAT_40000034 = uVar4;
      }
    }
    else {
      *(undefined4 *)(DAT_08007128 + 0x10) = 0;
    }
  }
  else {
    uVar3 = *(uint *)(DAT_08007128 + 0x2c);
    if (uVar4 < 0x3fe1) {
      uVar3 = ((uVar4 - 0x2080) * uVar3) / 0x1f60;
    }
    *(uint *)(DAT_08007128 + 0x10) = uVar3;
    uVar5 = puVar2[4];
    uVar4 = uVar3 + _DAT_40000034;
    if (uVar5 < uVar3 + _DAT_40000034) {
      uVar4 = uVar5;
    }
    *(uint *)(iVar1 + 0x10) = uVar3 + 0x10000;
    _DAT_40000034 = uVar4;
  }
  return;
}


