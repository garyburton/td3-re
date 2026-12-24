// 080073b8 FUN_080073b8

void FUN_080073b8(undefined4 param_1,undefined4 param_2)

{
  uint *puVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  undefined1 *puVar5;
  uint *puVar6;
  int iVar7;
  uint extraout_r1;
  uint uVar8;
  byte local_1e;
  undefined1 local_1d;
  
  pbVar2 = DAT_080074ac;
  iVar7 = DAT_080074a8;
  puVar1 = DAT_080074a4;
  uVar8 = DAT_080074a4[2];
  local_1e = (byte)((uint)param_1 >> 0x10);
  local_1d = (undefined1)((uint)param_1 >> 0x18);
  if ((*(char *)(DAT_080074a8 + 1) == '\x03') || (*(int *)(DAT_080074a8 + 0x20) != 0)) {
    FUN_08006570(local_1e,local_1d);
    uVar8 = (uint)*pbVar2;
    uVar3 = *puVar1;
    if (uVar3 != uVar8) {
      if (uVar3 != 0) {
        FUN_08007c6c(0,uVar3 & 0xff,0x40);
      }
      FUN_08007c88(0,*pbVar2,local_1d);
      *puVar1 = (uint)*pbVar2;
      uVar8 = extraout_r1;
    }
    FUN_080074f0(1,uVar8,param_1,param_2);
    return;
  }
  iVar4 = FUN_080068d4(local_1e);
  if (iVar4 != 0) {
    puVar5 = (undefined1 *)puVar1[2];
    if ((puVar5[8] == '\x01') && (*(uint *)(puVar5 + 4) != 0)) {
      FUN_08007c6c(*(uint *)(puVar5 + 4) & 0xff,*puVar5,0x40);
    }
    puVar6 = (uint *)puVar1[2];
    *puVar6 = (uint)local_1e;
    *(undefined1 *)(puVar6 + 2) = 1;
    if (puVar6[1] == 0) {
      FUN_08006594(iVar4,local_1d);
      if (1 < *(uint *)(iVar7 + 0x10)) {
        FUN_08007c88(*(undefined1 *)(puVar1[2] + 4),iVar4,local_1d);
      }
      *pbVar2 = (byte)iVar4;
      FUN_080074f0(1);
    }
    else {
      FUN_08007c88(puVar6[1] & 0xff,iVar4,local_1d);
    }
    iVar4 = *(int *)(puVar1[2] + 4);
    puVar1[2] = *(uint *)(puVar1[2] + 0xc);
    for (uVar3 = 0; uVar3 < *(uint *)(iVar7 + 0x18); uVar3 = uVar3 + 1) {
      if (*(uint *)(uVar8 + 0xc) == 0) {
        iVar7 = DAT_080074a8 + 0x24 + iVar4 * 0x10;
        *(int *)(uVar8 + 0xc) = iVar7;
        *(undefined4 *)(iVar7 + 0xc) = 0;
        return;
      }
      uVar8 = *(uint *)(uVar8 + 0xc);
    }
  }
  return;
}


