// 0800cbb4 FUN_0800cbb4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800cbb4(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  uVar3 = 0;
  puVar5 = _DAT_0800cc58 + 6;
  for (uVar4 = *_DAT_0800cc58 & _DAT_0800cc58[-1] & 0x3f; uVar4 != 0; uVar4 = uVar4 >> 1) {
    if ((uVar4 & 1) != 0) {
      iVar2 = uVar3 * 0x20;
      uVar1 = (_DAT_0800cc58[-3] | (*puVar5 >> uVar3 & 1) << 7) & *(uint *)(iVar2 + 0x50000908);
      if ((uVar1 & 1) != 0) {
        *puVar5 = *puVar5 & ~(1 << uVar3);
        *(undefined4 *)(iVar2 + 0x50000908) = 1;
        FUN_0800ca44(param_1,uVar3);
      }
      if ((int)(uVar1 << 0x1c) < 0) {
        *(undefined4 *)(iVar2 + 0x50000908) = 8;
      }
      if ((int)(uVar1 << 0x19) < 0) {
        *(undefined4 *)(iVar2 + 0x50000908) = 0x40;
      }
      if ((int)(uVar1 << 0x1e) < 0) {
        *(undefined4 *)(iVar2 + 0x50000908) = 2;
      }
      if ((int)(uVar1 << 0x18) < 0) {
        FUN_0800c610(param_1,uVar3);
        *(undefined4 *)(iVar2 + 0x50000908) = 0x80;
      }
    }
    uVar3 = uVar3 + 1 & 0xff;
  }
  return 1;
}


