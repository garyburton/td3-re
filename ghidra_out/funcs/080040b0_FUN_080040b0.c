// 080040b0 FUN_080040b0

void FUN_080040b0(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_080040d4;
  uVar2 = (**(code **)(DAT_080040d4 + 8))();
  FUN_080077a0();
  if (((int)(uVar2 << 0x10) < 0) || ((uVar2 & 0x600) != 0)) {
                    /* WARNING: Could not recover jumptable at 0x080040d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(iVar1 + 0xc))(0xff);
    return;
  }
  return;
}


