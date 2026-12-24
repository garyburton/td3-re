// 08003cec FUN_08003cec

void FUN_08003cec(void)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = (*(code *)*DAT_08003d20)(DAT_08003d24,8);
  if (iVar2 != 0) {
    (**(code **)(DAT_08003d28 + 0xc))(0x100);
    FUN_08002e86();
    FUN_080034d8(100);
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts(1);
    }
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableFIQinterrupts(1);
    }
    FUN_0800adf4(1);
  }
  return;
}


