// 080077a0 FUN_080077a0

void FUN_080077a0(void)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = FUN_0800b690();
  if (iVar2 != 2) {
    FUN_0800b300();
    FUN_0800b71c();
    FUN_0800b6a0(0xbb);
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


