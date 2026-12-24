// 08002c54 FUN_08002c54

void FUN_08002c54(void)

{
  int iVar1;
  ushort *puVar2;
  ushort *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  iVar1 = DAT_08002c8c;
  uVar6 = 0;
  uVar7 = 0;
  uVar5 = 0;
  uVar4 = 0;
  puVar2 = DAT_08002c88;
  do {
    uVar4 = uVar4 + 1;
    uVar6 = uVar6 + *puVar2;
    puVar3 = puVar2 + 2;
    uVar7 = uVar7 + puVar2[1];
    puVar2 = puVar2 + 3;
    uVar5 = uVar5 + *puVar3;
  } while (uVar4 < 8);
  *(uint *)(DAT_08002c8c + 8) = uVar6 >> 3;
  *(uint *)(iVar1 + 0xc) = uVar7 >> 3;
  *(uint *)(iVar1 + 0x10) = uVar5 >> 3;
  return;
}


