// 08004cc4 FUN_08004cc4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004cc4(void)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  
  _DAT_48000018 = 0x40;
  _DAT_48000028 = 0x40;
  iVar1 = 0x28;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
                    /* WARNING: Could not recover jumptable at 0x08002a3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


