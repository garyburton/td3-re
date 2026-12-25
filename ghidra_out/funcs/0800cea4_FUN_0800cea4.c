// 0800cea4 FUN_0800cea4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_0800cea4(int param_1,undefined4 param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uStack_20;
  
  uVar3 = 0;
  uStack_20 = param_2;
  if ((_DAT_50000014 & 1) == 0) {
    uVar4 = _DAT_50000014 & _DAT_50000018;
    if (uVar4 == 0) {
      uVar3 = 0;
    }
    else {
      if ((int)(uVar4 << 0xc) < 0) {
        uVar3 = func_0x0800cc5c(param_1);
      }
      if ((int)(uVar4 << 0xd) < 0) {
        uVar2 = func_0x0800cbb4(param_1);
        uVar3 = uVar3 | uVar2;
      }
      if ((int)(uVar4 << 0x1e) < 0) {
        _DAT_50000014 = 2;
      }
      if ((int)(uVar4 << 0x15) < 0) {
        _DAT_50000018 = _DAT_50000018 & 0xfffffbff;
        _DAT_50000014 = 0x400;
        uVar3 = uVar3 | 1;
      }
      if ((int)(uVar4 << 0x14) < 0) {
        uStack_20 = CONCAT31((int3)((uint)param_2 >> 8),*(char *)(param_1 + 6));
        uVar2 = *_DAT_0800cfc0;
        cVar1 = *(char *)(param_1 + 0xd);
        *(char *)(param_1 + 0xf) = cVar1;
        *(undefined1 *)(param_1 + 0xd) = 4;
        if (((*(char *)(param_1 + 6) != '\0') && ((uVar2 & 1) != 0)) && (cVar1 == '\x03')) {
          *_DAT_0800cfc4 = *_DAT_0800cfc4 | 3;
          func_0x0800b73c(1,0);
        }
        _DAT_50000014 = 0x800;
        uVar3 = uVar3 | 1;
      }
      if ((int)uVar4 < 0) {
        *(undefined1 *)(param_1 + 0xd) = 3;
        _DAT_50000014 = 0x80000000;
        uVar3 = uVar3 | 1;
      }
      if ((int)(uVar4 << 0x1c) < 0) {
        if ((undefined4 *)*_DAT_0800cfc8 != (undefined4 *)0x0) {
          (**(code **)*_DAT_0800cfc8)(param_1);
        }
        _DAT_50000014 = 8;
        uVar3 = uVar3 | 1;
      }
      if ((int)(uVar4 << 0x1b) < 0) {
        uVar2 = func_0x0800cde8(param_1);
        uVar3 = uVar3 | uVar2;
      }
      if ((int)(uVar4 << 0x13) < 0) {
        uVar2 = func_0x0800cce0(param_1);
        uVar3 = uVar3 | uVar2;
      }
      if ((int)(uVar4 << 0x12) < 0) {
        uVar2 = func_0x0800cb34(param_1);
        uVar3 = uVar3 | uVar2;
      }
      if ((int)(uVar4 << 0xb) < 0) {
        _DAT_50000014 = 0x100000;
        uVar3 = uVar3 | 1;
      }
      if ((int)(uVar4 << 10) < 0) {
        _DAT_50000014 = 0x200000;
        uVar3 = uVar3 | 1;
      }
    }
  }
  return CONCAT44(uStack_20,uVar3);
}


