// 08003684 thunk_FUN_08003654

void thunk_FUN_08003654(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  
  puVar1 = DAT_08003678;
  if (*DAT_08003674 << 0x10 < 0) {
    *DAT_08003678 = 0;
    uVar2 = DAT_0800367c;
  }
  else {
    *DAT_08003678 = 1;
    uVar2 = DAT_08003680;
  }
  *(undefined4 *)(puVar1 + 8) = uVar2;
  return;
}


