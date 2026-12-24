// 08007174 FUN_08007174

void FUN_08007174(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  uint uVar7;
  
  FUN_08003ae8(0x3000,DAT_080071e8,0x24);
  pbVar4 = DAT_080071ec;
  pbVar5 = DAT_080071e8;
  bVar1 = *DAT_080071e8;
  if (1 < bVar1 - 3) {
    FUN_08007154();
    return;
  }
  *DAT_080071ec = bVar1;
  bVar2 = pbVar5[1];
  pbVar4[1] = bVar2;
  *(undefined4 *)(pbVar4 + 4) = *(undefined4 *)(pbVar5 + 4);
  *(undefined4 *)(pbVar4 + 8) = *(undefined4 *)(pbVar5 + 8);
  uVar7 = *(uint *)(pbVar5 + 0xc);
  *(uint *)(pbVar4 + 0xc) = uVar7;
  *(undefined4 *)(pbVar4 + 0x10) = *(undefined4 *)(pbVar5 + 0x10);
  bVar3 = pbVar5[0x14];
  pbVar4[0x14] = bVar3;
  uVar6 = *(uint *)(pbVar5 + 0x18);
  *(uint *)(pbVar4 + 0x18) = uVar6;
  *(undefined4 *)(pbVar4 + 0x1c) = *(undefined4 *)(pbVar5 + 0x1c);
  if (4 < bVar2) {
    pbVar4[1] = 1;
  }
  if (0xf < uVar7) {
    pbVar4[0xc] = 0;
    pbVar4[0xd] = 0;
    pbVar4[0xe] = 0;
    pbVar4[0xf] = 0;
  }
  if (2 < bVar3) {
    pbVar4[0x14] = 2;
  }
  if (0x10 < uVar6) {
    pbVar4[0x18] = 0x10;
    pbVar4[0x19] = 0;
    pbVar4[0x1a] = 0;
    pbVar4[0x1b] = 0;
  }
  if (bVar1 == 4) {
    FUN_08006834();
    return;
  }
  return;
}


