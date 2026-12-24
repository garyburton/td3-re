// 080099c0 FUN_080099c0

void FUN_080099c0(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  
  uVar6 = FUN_08009a58(param_1,DAT_08009a30);
  puVar2 = DAT_08009a38;
  puVar1 = DAT_08009a34;
  puVar4 = (undefined4 *)((ulonglong)uVar6 >> 0x20);
  if ((int)uVar6 != 0) {
    for (; 0x40 < param_2; param_2 = param_2 - 0x40) {
      uVar3 = 0;
      do {
        uVar5 = *param_1;
        param_1 = param_1 + 1;
        uVar3 = uVar3 + 4;
        *puVar4 = uVar5;
        puVar4 = puVar4 + 1;
      } while (uVar3 < 0x40);
      FUN_08009a3c();
      FUN_0800c8b0(*puVar1,0x81,DAT_08009a30,0x40);
      *puVar2 = 0;
      puVar4 = DAT_08009a30;
    }
    if (param_2 != 0) {
      for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 4) {
        uVar5 = *param_1;
        param_1 = param_1 + 1;
        *puVar4 = uVar5;
        puVar4 = puVar4 + 1;
      }
      FUN_08009a3c();
      FUN_0800c8b0(*puVar1,0x81,DAT_08009a30,param_2);
      *puVar2 = 0;
    }
  }
  return;
}


