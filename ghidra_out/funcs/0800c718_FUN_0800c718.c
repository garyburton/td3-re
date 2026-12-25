// 0800c718 FUN_0800c718

void FUN_0800c718(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 1 << (param_2 & 0x7f);
  iVar1 = (param_2 & 0x7f) * 0x20;
  if (param_2 >> 7 == 0) {
    uVar2 = uVar2 << 0x10;
    *(uint *)(&DAT_50000b00 + iVar1) = *(uint *)(&DAT_50000b00 + iVar1) & 0xffff7fff;
  }
  else {
    *(uint *)(&DAT_50000900 + iVar1) = *(uint *)(&DAT_50000900 + iVar1) & 0xffff7fff;
  }
  *DAT_0800c75c = *DAT_0800c75c & ~uVar2;
  return;
}


