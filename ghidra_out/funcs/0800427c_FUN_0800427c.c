// 0800427c FUN_0800427c

void FUN_0800427c(undefined4 param_1)

{
  undefined4 *puVar1;
  
  if (*DAT_0800429c << 0x1a < 0) {
    DAT_0800429c[6] = 0x20;
    puVar1 = DAT_080042a0;
    DAT_080042a0[1] = param_1;
    *puVar1 = 1;
    return;
  }
  FUN_080041d4();
  return;
}


