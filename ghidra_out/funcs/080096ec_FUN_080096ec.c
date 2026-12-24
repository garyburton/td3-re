// 080096ec FUN_080096ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080096ec(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined1 uVar4;
  int iVar5;
  uint unaff_r5;
  
  if (*(int *)(DAT_08009774 + 4) == 0) {
    iVar5 = DAT_0800977c;
  }
  else {
    iVar5 = DAT_08009778;
  }
  cVar1 = *DAT_08009774;
  if (cVar1 == '\0') {
    unaff_r5 = 0x19;
  }
  else if (cVar1 == '\x01') {
    unaff_r5 = 10;
  }
  else if (cVar1 == '\x02') {
    unaff_r5 = 0x10;
  }
  else if (cVar1 == '\x03') {
    unaff_r5 = 0x14;
  }
  iVar2 = FUN_08002a5c();
  if (_DAT_e000e018 * iVar2 == unaff_r5 * ((uint)(_DAT_e000e018 * iVar2) / unaff_r5)) {
    *(undefined1 *)(iVar5 + 0x31) = 1;
    iVar2 = FUN_08002a5c();
    uVar3 = _DAT_e000e018 * iVar2 & 0x3f;
    *(char *)(iVar5 + 0x32) = (char)uVar3;
    uVar4 = 0xc;
  }
  else {
    *(undefined1 *)(iVar5 + 0x31) = 0;
    iVar2 = FUN_08002a5c();
    uVar3 = _DAT_e000e018 * iVar2 & 0x3f;
    *(char *)(iVar5 + 0x32) = (char)uVar3;
    uVar4 = 0x10;
  }
  if (0x10 < uVar3) {
    *(undefined1 *)(iVar5 + 0x32) = uVar4;
  }
  *(undefined1 *)(iVar5 + 0x32) = uVar4;
  return;
}


