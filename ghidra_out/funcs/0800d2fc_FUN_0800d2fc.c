// 0800d2fc FUN_0800d2fc

void FUN_0800d2fc(uint param_1,uint param_2)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if ((int)(uVar1 + 0x800000) < 0) {
      if ((int)(uVar1 - 0x800000) < 0) {
        return;
      }
      return;
    }
    if (param_1 << 1 < 0xff000000 && param_2 << 1 < 0xff000000) {
      return;
    }
  }
  else {
    bVar3 = SCARRY4(uVar1,0x800000);
    bVar2 = -1 < (int)(uVar1 + 0x800000);
    if (bVar2) {
      bVar3 = SBORROW4(uVar1,0x800000);
    }
    if (bVar2 && -1 < (int)(uVar1 - 0x800000)) {
      return;
    }
    if (!bVar3) {
      return;
    }
    if (-1 < (int)(param_1 + 0x800000) && -1 < (int)(param_2 + 0x800000)) {
      return;
    }
  }
  FUN_0800d536();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


