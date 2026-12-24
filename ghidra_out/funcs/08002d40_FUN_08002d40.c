// 08002d40 FUN_08002d40

void FUN_08002d40(void)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = DAT_08002d58;
  iVar1 = 8;
  if (*DAT_08002d58 == 0) {
    piVar2 = DAT_08002d5c + -4;
  }
  else {
    *DAT_08002d5c = 8;
    iVar1 = 0;
  }
  *piVar2 = iVar1;
  return;
}


