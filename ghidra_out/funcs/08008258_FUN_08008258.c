// 08008258 FUN_08008258

void FUN_08008258(void)

{
  int iVar1;
  uint uVar2;
  int extraout_r3;
  int iVar3;
  
  FUN_08008a38();
  iVar1 = DAT_0800828c;
  uVar2 = *(uint *)(DAT_08008290 + 0x18);
  if (uVar2 < *(uint *)(DAT_0800828c + 0x24)) {
    iVar3 = 1;
  }
  else {
    iVar3 = extraout_r3;
    if (*(uint *)(DAT_08008290 + 0x1c) < *(uint *)(DAT_0800828c + 0x28)) {
      iVar3 = 2;
    }
  }
  *(undefined4 *)(DAT_0800828c + 0x28) = *(undefined4 *)(DAT_08008290 + 0x1c);
  *(uint *)(iVar1 + 0x2c) = uVar2;
  if (iVar3 != 0) {
    *(undefined4 *)(iVar1 + 0x14) = 1;
  }
  return;
}


