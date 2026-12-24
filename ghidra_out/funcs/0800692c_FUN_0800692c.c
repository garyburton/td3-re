// 0800692c FUN_0800692c

void FUN_0800692c(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_08006950 + 4);
  if (iVar1 == 0) {
LAB_08006942:
    *DAT_08006954 = 0;
    return;
  }
  if (iVar1 == 1) {
    iVar1 = 3;
  }
  else if (iVar1 != 2) {
    if (iVar1 != 3) goto LAB_08006942;
    iVar1 = 1;
  }
  *DAT_08006954 = (char)iVar1;
  return;
}


