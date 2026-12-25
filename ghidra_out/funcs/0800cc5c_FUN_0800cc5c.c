// 0800cc5c FUN_0800cc5c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800cc5c(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  for (uVar3 = (*_DAT_0800ccdc & _DAT_0800ccdc[-1] & 0x3f0000) >> 0x10; uVar3 != 0;
      uVar3 = uVar3 >> 1) {
    if ((uVar3 & 1) != 0) {
      iVar2 = uVar4 * 0x20;
      uVar1 = _DAT_0800ccdc[-2] & *(uint *)(iVar2 + 0x50000b08);
      if ((uVar1 & 1) != 0) {
        *(undefined4 *)(iVar2 + 0x50000b08) = 1;
        func_0x0800cfcc(param_1,uVar4);
      }
      if ((int)(uVar1 << 0x1e) < 0) {
        *(undefined4 *)(iVar2 + 0x50000b08) = 2;
      }
      if ((int)(uVar1 << 0x1c) < 0) {
        func_0x0800d174(param_1);
        *(undefined4 *)(iVar2 + 0x50000b08) = 8;
      }
      if ((int)(uVar1 << 0x19) < 0) {
        *(undefined4 *)(iVar2 + 0x50000b08) = 0x40;
      }
    }
    uVar4 = uVar4 + 1 & 0xff;
  }
  return 1;
}


