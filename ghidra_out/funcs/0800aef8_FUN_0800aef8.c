// 0800aef8 FUN_0800aef8

void FUN_0800aef8(int param_1,uint param_2)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = DAT_0800af1c;
  if (param_1 == 1) {
    uVar2 = *DAT_0800af1c & 0xfff1ffff;
  }
  else {
    if (param_1 != 2) {
      return;
    }
    uVar2 = *DAT_0800af1c & 0xffff8fff;
  }
  *DAT_0800af1c = uVar2;
  *puVar1 = *puVar1 | param_2;
  return;
}


