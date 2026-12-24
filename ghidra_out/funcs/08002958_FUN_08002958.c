// 08002958 FUN_08002958

void FUN_08002958(void)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  int iVar2;
  undefined4 *puVar3;
  
  iVar1 = DAT_08002984;
  puVar3 = (undefined4 *)((int)&DAT_08002984 + DAT_08002984);
  iVar2 = DAT_08002984 + 0x8002983;
  if (puVar3 == (undefined4 *)((int)&DAT_08002984 + DAT_08002988)) {
    FUN_08002a10();
  }
  UNRECOVERED_JUMPTABLE = *(code **)(iVar1 + 0x8002990);
  if (((uint)UNRECOVERED_JUMPTABLE & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)(iVar2 - (int)UNRECOVERED_JUMPTABLE);
  }
                    /* WARNING: Could not recover jumptable at 0x08002982. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (*puVar3,*(undefined4 *)((int)&DAT_08002988 + iVar1),*(undefined4 *)(iVar1 + 0x800298c))
  ;
  return;
}


