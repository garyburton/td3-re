// 08004994 FUN_08004994

void FUN_08004994(undefined4 param_1,uint param_2,int param_3,uint param_4)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  bVar1 = false;
  uVar4 = 0;
  while( true ) {
    FUN_080048c4();
    iVar2 = FUN_08004848(param_1);
    if (iVar2 != 0) {
      bVar1 = true;
      FUN_08004848(param_2 >> 8);
      FUN_08004848(param_2 & 0xff);
      for (uVar3 = 0; uVar3 < param_4; uVar3 = uVar3 + 1) {
        FUN_08004848(*(undefined1 *)(param_3 + uVar3));
      }
    }
    FUN_080048e8();
    if (bVar1) break;
    FUN_080034d8(1);
    uVar4 = uVar4 + 1;
    if (4 < uVar4) {
      return;
    }
  }
  return;
}


