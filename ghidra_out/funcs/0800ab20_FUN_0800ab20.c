// 0800ab20 FUN_0800ab20

void FUN_0800ab20(undefined1 *param_1)

{
  byte bVar1;
  undefined1 *puVar2;
  
  puVar2 = DAT_0800ab50;
  *DAT_0800ab50 = *param_1;
  bVar1 = param_1[1];
  puVar2[1] = bVar1;
  *(uint *)(puVar2 + 4) =
       (uint)(byte)param_1[2] | (uint)(byte)param_1[3] << 7 | (uint)(byte)param_1[4] << 0xe;
  puVar2[2] = param_1[5];
  if (4 < bVar1) {
    puVar2[1] = 0;
    *puVar2 = 0;
    puVar2[2] = 0;
  }
  return;
}


