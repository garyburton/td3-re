// 08004384 FUN_08004384

void FUN_08004384(void)

{
  undefined4 uVar1;
  int extraout_r3;
  uint uVar2;
  
  uVar1 = DAT_080043e0;
  FUN_0800b432(DAT_080043e0,1,1,0x7000);
  FUN_0800b47a(uVar1,0,3,0x7000);
  FUN_0800b432(0x48000000,1,1,0xe0);
  FUN_0800b47a(0x48000000,0,3,0xe0);
  do {
    FUN_08005fa8();
  } while (extraout_r3 + 1U < 0x17);
  FUN_08005fcc();
  uVar2 = 0;
  do {
    FUN_08005f34();
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return;
}


