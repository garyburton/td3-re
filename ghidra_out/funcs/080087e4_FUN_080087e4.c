// 080087e4 FUN_080087e4

void FUN_080087e4(void)

{
  int *piVar1;
  
  piVar1 = DAT_08008818;
  if (*DAT_08008818 != 0) {
    *DAT_08008818 = 0;
    FUN_08008884();
    if (piVar1[1] != 0) {
      piVar1[1] = 0;
      FUN_08005c08();
      FUN_08004fd8();
      FUN_08007784();
      FUN_080037c4();
      FUN_08007dd0();
      return;
    }
  }
  return;
}


