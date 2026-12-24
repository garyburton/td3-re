// 0800bf24 FUN_0800bf24

void FUN_0800bf24(uint *param_1,ushort *param_2)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  
  param_1[10] = (uint)*param_2;
  puVar2 = DAT_0800bfb0;
  puVar1 = DAT_0800bfac;
  if (((param_1 == DAT_0800bfac) || (param_1 == (uint *)0x40000000)) || (param_1 == DAT_0800bfb0)) {
    *param_1 = *param_1 & 0xffffff8f;
    *param_1 = *param_1 | (uint)param_2[1];
    *param_1 = *param_1 | (uint)param_2[2];
  }
  param_1[0xb] = *(uint *)(param_2 + 4);
  puVar5 = DAT_0800bfbc;
  puVar4 = DAT_0800bfb8;
  puVar3 = DAT_0800bfb4;
  if ((((param_1 == puVar1) || (param_1 == (uint *)0x40000000)) ||
      ((param_1 == puVar2 || ((param_1 == DAT_0800bfc0 || (param_1 == DAT_0800bfb4)))))) ||
     ((param_1 == DAT_0800bfb8 || (param_1 == DAT_0800bfbc)))) {
    *param_1 = *param_1 & 0xfffffcff;
    *param_1 = *param_1 | (uint)param_2[6];
  }
  if ((((param_1 == puVar1) || (param_1 == puVar3)) || (param_1 == puVar4)) || (param_1 == puVar5))
  {
    param_1[0xc] = (uint)(byte)param_2[7];
  }
  param_1[5] = param_1[5] | 1;
  return;
}


