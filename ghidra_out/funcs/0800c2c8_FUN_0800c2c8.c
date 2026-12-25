// 0800c2c8 FUN_0800c2c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c2c8(char *param_1,undefined4 param_2,int param_3,int param_4)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  
  uVar5 = _DAT_50000028;
  *DAT_0800c400 = 0;
  puVar1 = DAT_0800c404;
  *DAT_0800c404 = *DAT_0800c404 & 0xffffe7ff;
  *puVar1 = *puVar1;
  if (*param_1 == '\x01') {
    *puVar1 = *puVar1 & 0xfffffffc;
    *puVar1 = *puVar1 | 3;
    param_3 = DAT_0800c408;
    _DAT_50000024 = _DAT_50000024 & 0xffff0000 | 0x80;
    uVar5 = 0x400080;
    _DAT_50000028 = 0x400080;
    uVar3 = 0x80;
    uVar2 = 1;
    do {
      uVar3 = uVar3 + *(ushort *)(param_3 + uVar2 * 2 + -2);
      param_4 = uVar2 * 4 + 0x50000000;
      *(uint *)(uVar2 * 4 + 0x50000100) = (uint)*(ushort *)(param_3 + uVar2 * 2) << 0x10 | uVar3;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 4);
  }
  FUN_0800c4d4(param_1,0x10,param_3,param_4,uVar5);
  FUN_0800c4a8(param_1);
  puVar1 = DAT_0800c404;
  DAT_0800c404[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0xffffffff;
  puVar1[7] = 0;
  for (uVar2 = 0; uVar2 < (byte)param_1[4]; uVar2 = uVar2 + 1) {
    iVar4 = uVar2 * 0x20;
    if (*(int *)(&DAT_50000900 + iVar4) < 0) {
      *(uint *)(&DAT_50000900 + iVar4) = *(uint *)(&DAT_50000900 + iVar4) | 0x48000000;
    }
    else {
      *(undefined4 *)(&DAT_50000900 + iVar4) = 0;
    }
    if (*(int *)(&DAT_50000b00 + iVar4) < 0) {
      *(uint *)(&DAT_50000b00 + iVar4) = *(uint *)(&DAT_50000b00 + iVar4) | 0x48000000;
    }
    else {
      *(undefined4 *)(&DAT_50000b00 + iVar4) = 0;
    }
    *(undefined4 *)(iVar4 + 0x50000910) = 0;
    *(undefined4 *)(&DAT_50000b10 + iVar4) = 0;
    *(undefined4 *)(iVar4 + 0x50000908) = 0xff;
    *(undefined4 *)(iVar4 + 0x50000b08) = 0xff;
  }
  _DAT_50000014 = 0xbfffffff;
  _DAT_50000004 = 0xffffffff;
  _DAT_50000018 = DAT_0800c40c & ~DAT_0800c410 | DAT_0800c410;
  return 0;
}


