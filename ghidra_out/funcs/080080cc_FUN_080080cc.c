// 080080cc FUN_080080cc

void FUN_080080cc(void)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  
  piVar5 = DAT_08008180;
  piVar4 = DAT_0800817c;
  pbVar2 = DAT_08008174;
  iVar3 = DAT_08008170;
  uVar6 = (uint)*DAT_08008174;
  if (*DAT_0800816c == '\x01') {
    if (*(int *)(DAT_08008174 + 0x34) == 0) {
      if (*(byte *)(DAT_08008170 + 0xfa) == uVar6) {
        *DAT_08008174 = 0;
        iVar7 = *piVar5;
        if (*piVar4 != iVar7) {
          *piVar4 = iVar7;
          piVar4[1] = piVar5[1];
          FUN_080039bc();
        }
      }
      else if (uVar6 < 0xf9) {
        *DAT_08008174 = *DAT_08008174 + 1;
      }
      else {
        *DAT_08008174 = 0;
      }
    }
    else {
      *DAT_08008174 = *(byte *)(DAT_08008170 + 0xfb);
      pbVar2[0x34] = 0;
      pbVar2[0x35] = 0;
      pbVar2[0x36] = 0;
      pbVar2[0x37] = 0;
    }
    FUN_08007c28(*(byte *)(iVar3 + (uint)*pbVar2) & 0xf);
    bVar1 = *(byte *)(iVar3 + (uint)*pbVar2);
    pbVar2[0x38] = 0;
    pbVar2[0x39] = 0;
    pbVar2[0x3a] = 0;
    pbVar2[0x3b] = 0;
    *(uint *)(pbVar2 + 0x2c) = (uint)(bVar1 >> 4);
  }
  else {
    if ((*DAT_0800816c == '\0') && (*DAT_08008184 == 0)) {
      *(uint *)(DAT_08008174 + 0x2c) = (uint)(*(byte *)(DAT_08008170 + uVar6) >> 4);
    }
    else {
      *(undefined4 *)(DAT_08008174 + 0x2c) = *DAT_08008178;
    }
    if (*(uint *)(DAT_08008188 + 4) < *(uint *)(DAT_08008188 + 0xc)) {
      *(uint *)(DAT_08008188 + 4) = *(uint *)(DAT_08008188 + 4) + 1;
    }
    else {
      FUN_080077d0();
    }
  }
  pbVar2[8] = 0;
  pbVar2[9] = 0;
  pbVar2[10] = 0;
  pbVar2[0xb] = 0;
  pbVar2[0x14] = 0;
  pbVar2[0x15] = 0;
  pbVar2[0x16] = 0;
  pbVar2[0x17] = 0;
  FUN_08003920();
  return;
}


