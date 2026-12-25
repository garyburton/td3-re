// 0800b004 FUN_0800b004

void FUN_0800b004(int param_1)

{
  int *piVar1;
  
  piVar1 = DAT_0800b020;
  *DAT_0800b020 = param_1;
  FUN_0800b028(1);
  do {
  } while (*piVar1 != 0);
  FUN_0800befc(DAT_0800b024);
  return;
}


