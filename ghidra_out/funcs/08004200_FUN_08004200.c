// 08004200 FUN_08004200

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004200(void)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 *puVar3;
  
  FUN_0800b9b4(0x512);
  FUN_0800b432(DAT_08004278,0,0,0x10);
  puVar3 = (undefined4 *)(DAT_08004278 + 0x28);
  *puVar3 = 0x20;
  FUN_080034d8(0x32);
  if ((_DAT_48000010 << 0x15 < 0) || (piVar2 = (int *)(DAT_08004278 + 0x10), *piVar2 << 0x1b < 0)) {
    FUN_0800aa18(6,0);
    return;
  }
  *(undefined4 *)(DAT_08004278 + 0x18) = 0x20;
  FUN_080034d8(0x32);
  if ((_DAT_48000010 << 0x15 < 0) && (*piVar2 << 0x1b < 0)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  FUN_0800aa18(6,uVar1,0);
  *puVar3 = 0x20;
  return;
}


