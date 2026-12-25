// 0800b73c FUN_0800b73c

void FUN_0800b73c(uint param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_0800b76c;
  *DAT_0800b76c = *DAT_0800b76c & 0xfffffffc;
  *puVar1 = *puVar1 | param_1;
  puVar1 = DAT_0800b770;
  *DAT_0800b770 = *DAT_0800b770 | 4;
  if (param_2 == 0) {
    WaitForInterrupt();
  }
  else {
    WaitForEvent();
    WaitForEvent();
  }
  *puVar1 = *puVar1 & 0xfffffffb;
  return;
}


