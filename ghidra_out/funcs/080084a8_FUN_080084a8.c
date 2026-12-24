// 080084a8 FUN_080084a8

uint FUN_080084a8(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar2 = DAT_08008524;
  uVar3 = DAT_08008520;
  cVar1 = *(char *)(DAT_08008524 + 0x44);
  uVar4 = 0x400000;
  if (cVar1 != '\0') {
    if (cVar1 == '\x01') {
      uVar4 = 0x100000;
    }
    else if (cVar1 == '\x02') {
      uVar4 = 0x40000;
    }
    else if (cVar1 == '\x03') {
      uVar4 = 0x20000;
    }
    else {
      *(undefined1 *)(DAT_08008524 + 0x44) = 0;
    }
  }
  cVar1 = *(char *)(iVar2 + 0x45);
  if (cVar1 == '\0') {
    uVar4 = uVar4 | 0x8000;
  }
  else if (cVar1 == '\x01') {
    uVar4 = uVar4 | 0x2000;
  }
  else {
    if (cVar1 != '\x02') {
      if (cVar1 == '\x03') {
        uVar4 = uVar4 | 0x400;
        goto LAB_0800850a;
      }
      *(undefined1 *)(iVar2 + 0x45) = 2;
    }
    uVar4 = uVar4 | 0x800;
  }
LAB_0800850a:
  if (0x31 < *(uint *)(iVar2 + 0x38)) {
    *(undefined4 *)(iVar2 + 0x38) = 0;
    return uVar3;
  }
  uVar5 = *(uint *)(iVar2 + 0x38) + 1;
  *(uint *)(iVar2 + 0x38) = uVar5;
  if (0x19 < uVar5) {
    uVar3 = uVar3 & ~uVar4;
  }
  return uVar3;
}


