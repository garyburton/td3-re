// 08002d60 FUN_08002d60

undefined4 FUN_08002d60(uint param_1,uint param_2,uint param_3)

{
  short sVar1;
  int *piVar2;
  ushort uVar3;
  
  piVar2 = DAT_08002da0;
  uVar3 = *(ushort *)(DAT_08002d9c + param_2 * 2);
  sVar1 = (short)param_1;
  if (param_1 < uVar3) {
    uVar3 = uVar3 - sVar1;
  }
  else {
    uVar3 = sVar1 - uVar3;
  }
  if (uVar3 <= param_3) {
    return 0;
  }
  *(short *)(DAT_08002d9c + param_2 * 2) = sVar1;
  if (*piVar2 != 0) {
    FUN_0800aa18(param_2 & 0xff,param_1 & 0x7f,(param_1 & 0x7fff) >> 7);
  }
  return 1;
}


