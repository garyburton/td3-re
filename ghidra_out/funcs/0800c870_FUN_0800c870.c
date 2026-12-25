// 0800c870 FUN_0800c870

void FUN_0800c870(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = (param_2 & 0x7f) * 0x20;
  if (param_2 >> 7 == 0) {
    *(uint *)(&DAT_50000b00 + iVar1) = *(uint *)(&DAT_50000b00 + iVar1) | 0x200000;
    return;
  }
  uVar2 = *(uint *)(&DAT_50000900 + iVar1);
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 | 0x40000000;
  }
  *(uint *)(&DAT_50000900 + iVar1) = uVar2 | 0x200000;
  return;
}


