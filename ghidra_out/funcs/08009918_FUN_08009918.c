// 08009918 FUN_08009918

void FUN_08009918(uint param_1)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = DAT_08009948;
  for (uVar1 = 0; uVar1 < param_1; uVar1 = uVar1 + 1) {
    *puVar2 = 0xf80f;
    puVar2 = puVar2 + 1;
  }
  FUN_08009a3c();
  FUN_0800c8b0(*DAT_0800994c,0x81,DAT_08009948,param_1 << 2);
  *DAT_08009950 = 0;
  return;
}


