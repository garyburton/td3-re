// 08009dd4 FUN_08009dd4

void FUN_08009dd4(undefined1 *param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = DAT_08009e14;
  if (*DAT_08009e10 != '\x04') {
    for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
      do {
        iVar2 = FUN_0800c20e(uVar1,0x706);
      } while (iVar2 == 0);
      FUN_0800c1bc(uVar1,*param_1);
      param_1 = param_1 + 1;
    }
  }
  return;
}


