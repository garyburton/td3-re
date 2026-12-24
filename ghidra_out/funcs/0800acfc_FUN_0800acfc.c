// 0800acfc FUN_0800acfc

void FUN_0800acfc(void)

{
  char *pcVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  
  FUN_08003ae8(0x3080,DAT_0800adb0,0xc);
  pcVar1 = DAT_0800adb0;
  if (*DAT_0800adb0 != -0x5b) {
    FUN_08006e98();
    FUN_0800ac78();
    return;
  }
  if ((byte)DAT_0800adb0[1] < 0x11) {
    *DAT_0800adb4 = (uint)(byte)DAT_0800adb0[1];
  }
  else {
    *DAT_0800adb4 = 0;
  }
  if ((byte)pcVar1[2] < 0x10) {
    *DAT_0800adb8 = (uint)(byte)pcVar1[2];
  }
  else {
    *DAT_0800adb8 = 0;
  }
  bVar3 = pcVar1[3];
  if (0x18 < bVar3) {
    bVar3 = 0xc;
  }
  *DAT_0800adbc = bVar3;
  if ((byte)pcVar1[4] < 0xd) {
    *DAT_0800adc0 = pcVar1[4];
  }
  else {
    *DAT_0800adc0 = 2;
  }
  if ((byte)pcVar1[5] < 3) {
    *DAT_0800adc4 = pcVar1[5];
  }
  else {
    *DAT_0800adc4 = 2;
  }
  iVar2 = DAT_0800adc8;
  if ((byte)pcVar1[10] < 4) {
    *(char *)(DAT_0800adc8 + 0x45) = pcVar1[10];
  }
  else {
    *(undefined1 *)(DAT_0800adc8 + 0x45) = 2;
  }
  *(bool *)(iVar2 + 0x47) = pcVar1[8] != '\0';
  if ((byte)pcVar1[0xb] < 4) {
    *(char *)(iVar2 + 0x44) = pcVar1[0xb];
  }
  else {
    *(undefined1 *)(iVar2 + 0x44) = 0;
  }
  if ((byte)pcVar1[7] < 3) {
    *DAT_0800adcc = (uint)(byte)pcVar1[7];
  }
  else {
    *DAT_0800adcc = 0;
  }
  uVar4 = (uint)(byte)pcVar1[9];
  if (0x7f < uVar4) {
    uVar4 = 0x60;
  }
  *DAT_0800add0 = uVar4;
  return;
}


