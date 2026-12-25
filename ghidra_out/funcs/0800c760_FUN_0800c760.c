// 0800c760 FUN_0800c760

void FUN_0800c760(int param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  bool bVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined1 *puVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  bVar2 = *(byte *)(param_2 + 2);
  uVar11 = (uint)*(ushort *)(param_2 + 4);
  uVar6 = bVar2 & 0x7f;
  uVar10 = *(byte *)(param_2 + 3) & 3;
  uVar9 = 1 << uVar6;
  iVar7 = uVar6 * 0x20;
  param_1 = param_1 + uVar6 * 0x18;
  if (-1 < (char)bVar2) {
    uVar6 = *(uint *)(&DAT_50000b00 + iVar7);
    uVar9 = uVar9 << 0x10;
    puVar8 = (undefined1 *)(param_1 + 0x9c);
  }
  else {
    uVar6 = *(uint *)(&DAT_50000900 + iVar7);
    puVar8 = (undefined1 *)(param_1 + 0x3c);
  }
  bVar3 = -1 >= (char)bVar2;
  if (-1 < (int)(uVar6 << 0x10)) {
    uVar1 = uVar10 << 0x12;
    uVar5 = uVar6 & 0xfff3f800 | uVar11 | uVar1;
    if (bVar3) {
      uVar5 = uVar6 & 0xfc33f800 | uVar11 | uVar1 | (bVar2 & 0x7f) << 0x16;
    }
    uVar6 = uVar5 | 0x10008000;
  }
  if (bVar3) {
    *(uint *)(&DAT_50000900 + iVar7) = uVar6;
  }
  else if (!bVar3) {
    *(uint *)(&DAT_50000b00 + iVar7) = uVar6;
  }
  puVar4 = DAT_0800c7ec;
  *(uint *)(puVar8 + 4) = uVar11;
  *puVar8 = (char)uVar10;
  *puVar4 = *puVar4 | uVar9;
  return;
}


