// 08009fa8 FUN_08009fa8

void FUN_08009fa8(void)

{
  undefined4 uVar1;
  undefined4 local_10;
  undefined1 uStack_7;
  undefined1 uStack_6;
  undefined1 uStack_5;
  undefined1 local_4;
  
  if (*(byte *)(DAT_08009ffc + 0xc) == 0xf0) {
    FUN_0800a148((undefined4 *)(DAT_08009ffc + 0xc),0);
    return;
  }
  uVar1 = *(undefined4 *)(DAT_08009ffc + 0xc);
  uStack_7 = (undefined1)uVar1;
  uStack_6 = (undefined1)((uint)uVar1 >> 8);
  uStack_5 = (undefined1)((uint)uVar1 >> 0x10);
  local_10 = CONCAT13(uStack_5,CONCAT12(uStack_6,CONCAT11(uStack_7,*(byte *)(DAT_08009ffc + 0xc) >>
                                                                   4)));
  FUN_080061f0(local_10,local_4,0);
  return;
}


