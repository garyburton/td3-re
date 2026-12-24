// 08003ae8 FUN_08003ae8

void FUN_08003ae8(uint param_1,int param_2,int param_3)

{
  bool bVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  if (0x8000 < param_3 + param_1) {
    param_3 = 0x8000 - param_1;
  }
  bVar1 = false;
  uVar5 = 0;
  while( true ) {
    FUN_080048c4();
    iVar3 = FUN_08004848(0xa0);
    if (iVar3 != 0) {
      bVar1 = true;
      FUN_08004848((param_1 & 0xffff) >> 8);
      FUN_08004848(param_1 & 0xff);
      FUN_080046e0();
      FUN_08004848(0xa1);
      FUN_080049ec(0x10);
      for (uVar4 = 0; uVar4 < param_3 - 1U; uVar4 = uVar4 + 1) {
        uVar2 = FUN_0800478c(1);
        *(undefined1 *)(param_2 + uVar4) = uVar2;
      }
      uVar2 = FUN_0800478c(0);
      *(undefined1 *)(param_2 + uVar4) = uVar2;
    }
    FUN_080048e8();
    if (bVar1) break;
    FUN_080034d8(1);
    uVar5 = uVar5 + 1;
    if (4 < uVar5) {
      return;
    }
  }
  return;
}


