// 08006008 FUN_08006008

void FUN_08006008(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if ((param_1 & 1) == 0) {
      FUN_08005fa8();
    }
    else {
      FUN_08005fe4();
    }
    param_1 = param_1 >> 1;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x17);
  FUN_08005fcc();
  return;
}


