// 0800d040 FUN_0800d040

void FUN_0800d040(int param_1,int param_2)

{
  byte bVar1;
  undefined1 uVar2;
  
  if ((*(short *)(param_2 + 4) == 0) && (*(short *)(param_2 + 6) == 0)) {
    bVar1 = *(byte *)(param_2 + 2);
    if (*(char *)(param_1 + 0xd) != '\x03') {
      *DAT_0800d080 = *DAT_0800d080 | (bVar1 & 0x7f) << 4;
      FUN_0800c5ca(param_1);
      if ((bVar1 & 0x7f) == 0) {
        uVar2 = 1;
      }
      else {
        uVar2 = 2;
      }
      *(undefined1 *)(param_1 + 0xd) = uVar2;
      return;
    }
  }
  FUN_0800c870(param_1,0x80);
  FUN_0800c870(param_1,0);
  FUN_0800c414(param_1);
  return;
}


