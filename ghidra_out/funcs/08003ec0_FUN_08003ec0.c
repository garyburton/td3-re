// 08003ec0 FUN_08003ec0

void FUN_08003ec0(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_08003ef8;
  uVar2 = param_2 * param_1;
  if (*(int *)(DAT_08003ef8 + 0x30) == 0) {
    if (0x76b < uVar2) {
      uVar2 = DAT_08003efc / uVar2;
      *(uint *)(DAT_08003ef8 + 0x18) = uVar2;
      if (uVar2 < 0x12d) {
        return;
      }
      *(undefined4 *)(iVar1 + 0x18) = 300;
      return;
    }
    uVar3 = 1;
  }
  else {
    if (uVar2 < 0x7b3) {
      return;
    }
    uVar3 = 0;
  }
  *(undefined4 *)(DAT_08003ef8 + 0x30) = uVar3;
  return;
}


