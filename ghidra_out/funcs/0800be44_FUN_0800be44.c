// 0800be44 FUN_0800be44

void FUN_0800be44(int param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = param_1 - DAT_0800bebc;
  if (param_1 == DAT_0800bebc) {
    uVar3 = 0x30b;
  }
  else if (param_1 < DAT_0800bebc) {
    if (param_1 == 0x40000000) {
      uVar3 = 0x400;
    }
    else {
      param_1 = param_1 + DAT_0800bec0;
      if (param_1 == 0) {
        uVar3 = 0x401;
      }
      else if (param_1 == 0xc00) {
        uVar3 = 0x404;
      }
      else {
        if (param_1 != 0x1c00) {
          return;
        }
        uVar3 = 0x408;
      }
    }
  }
  else if (iVar2 == 0x1400) {
    uVar3 = 0x310;
  }
  else if (iVar2 == 0x1800) {
    uVar3 = 0x311;
  }
  else {
    if (iVar2 != 0x1c00) {
      return;
    }
    uVar3 = 0x312;
  }
  FUN_0800b9ec(uVar3);
  puVar1 = (uint *)(DAT_0800b9e8 + (uVar3 >> 6));
  *puVar1 = *puVar1 & ~(1 << (uVar3 & 0x1f));
  return;
}


