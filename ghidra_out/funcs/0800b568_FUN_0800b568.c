// 0800b568 FUN_0800b568

void FUN_0800b568(uint param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  iVar1 = 0;
  uVar3 = *DAT_0800b5e4 & 0x700;
  if (uVar3 == 0x500) {
    iVar2 = 2;
    iVar1 = 2;
  }
  else if (uVar3 < 0x501) {
    if (uVar3 == 0x300) {
      iVar2 = 4;
    }
    else if (uVar3 == 0x400) {
      iVar2 = 3;
      iVar1 = 1;
    }
  }
  else if (uVar3 == 0x600) {
    iVar2 = 1;
    iVar1 = 3;
  }
  else if (uVar3 == 0x700) {
    iVar1 = 4;
  }
  *(char *)(param_1 + 0xe000e400) =
       (char)((0xfU >> (4U - iVar1 & 0xff) & param_3 | param_2 << (4U - iVar2 & 0xff)) << 4);
  *(int *)((param_1 >> 5) * 4 + -0x1fff1f00) = 1 << (param_1 & 0x1f);
  return;
}


