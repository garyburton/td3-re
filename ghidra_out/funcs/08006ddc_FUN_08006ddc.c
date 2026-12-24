// 08006ddc FUN_08006ddc

void FUN_08006ddc(uint param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  piVar1 = DAT_08006e04;
  uVar2 = param_1 & 0x7f;
  if (uVar2 < 0x18) {
    iVar3 = 1;
  }
  else if (uVar2 < 0x24) {
    iVar3 = 2;
  }
  else {
    iVar3 = 3;
  }
  *DAT_08006e04 = iVar3;
  if ((uVar2 != 0x30) && ((int)(param_1 << 0x18) < 0)) {
    *piVar1 = iVar3 + -1;
  }
  return;
}


