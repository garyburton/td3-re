// 08003570 FUN_08003570

uint FUN_08003570(uint param_1)

{
  char cVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  iVar3 = DAT_080035f4;
  pbVar2 = DAT_080035f0;
  uVar7 = *(uint *)(DAT_080035f4 + 8);
  for (uVar5 = 0; (uVar5 < uVar7 && (DAT_080035f0[uVar5] != param_1)); uVar5 = uVar5 + 1) {
  }
  for (; iVar4 = DAT_080035f8, uVar5 < uVar7; uVar5 = uVar5 + 1) {
    pbVar2[uVar5] = pbVar2[uVar5 + 1];
  }
  if (uVar7 < 2) {
    param_1 = 0;
    *(undefined4 *)(iVar3 + 8) = 0;
  }
  else {
    uVar5 = uVar7 - 1;
    *(uint *)(iVar3 + 8) = uVar5;
    if (*(char *)(iVar4 + 1) == '\x03') {
      cVar1 = *(char *)(iVar4 + 0x14);
    }
    else {
      cVar1 = *(char *)(iVar3 + 4);
    }
    if (cVar1 == '\0') {
      uVar7 = (uint)*pbVar2;
      for (uVar6 = 0; uVar6 < uVar5; uVar6 = uVar6 + 1) {
        if (pbVar2[uVar6] < uVar7) {
          uVar7 = (uint)pbVar2[uVar6];
        }
      }
      return uVar7;
    }
    if (cVar1 == '\x01') {
      uVar7 = (uint)*pbVar2;
      for (uVar6 = 0; uVar6 < uVar5; uVar6 = uVar6 + 1) {
        if (uVar7 < pbVar2[uVar6]) {
          uVar7 = (uint)pbVar2[uVar6];
        }
      }
      return uVar7;
    }
    if (cVar1 == '\x02') {
      return (uint)pbVar2[uVar7 - 2];
    }
  }
  return param_1;
}


