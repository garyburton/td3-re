// 0800b09c FUN_0800b09c

void FUN_0800b09c(int param_1)

{
  int *piVar1;
  
  piVar1 = DAT_0800b0b8;
  *DAT_0800b0b8 = param_1;
  FUN_0800b028(2);
  do {
  } while (*piVar1 != 0);
  FUN_0800befc(DAT_0800b0bc);
  return;
}


