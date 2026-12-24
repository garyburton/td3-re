// 0800b300 FUN_0800b300

void FUN_0800b300(void)

{
  int iVar1;
  
  iVar1 = DAT_0800b314;
  if (*(int *)(DAT_0800b314 + 0x10) << 0x18 < 0) {
    *(undefined4 *)(DAT_0800b314 + 4) = DAT_0800b318;
    *(undefined4 *)(iVar1 + 4) = DAT_0800b31c;
  }
  return;
}


