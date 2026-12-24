// 080035fc FUN_080035fc

void FUN_080035fc(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  byte bVar3;
  undefined4 *puVar4;
  
  pbVar2 = DAT_08003650;
  puVar1 = DAT_0800364c;
  if (*DAT_08003644 != '\0') {
    if (*DAT_08003648 != 0xffffff) {
      *DAT_0800364c = 0x20;
      return;
    }
    puVar4 = DAT_0800364c + 4;
    bVar3 = *DAT_08003650 + 1;
    *DAT_08003650 = bVar3;
    if (bVar3 == 0x31) {
      *puVar1 = 0x20;
      *puVar4 = 8;
      return;
    }
    if (0x62 < bVar3) {
      *pbVar2 = 0;
      *puVar4 = 0x20;
      *puVar1 = 8;
    }
  }
  return;
}


