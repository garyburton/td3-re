// 080067c0 FUN_080067c0

void FUN_080067c0(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 local_10;
  
  local_10 = in_r3;
  if (*DAT_08006808 != 0) {
    *DAT_08006808 = 0;
    FUN_08006728();
  }
  if (*DAT_0800680c != 0) {
    iVar1 = *DAT_0800680c;
    *DAT_0800680c = 0;
    FUN_08006664(iVar1);
  }
  if (*DAT_08006810 != 0) {
    local_10 = DAT_08006814;
    *DAT_08006810 = 0;
    if (*(int *)(DAT_08006818 + 0x1c) != 0) {
      FUN_08007d90(*(undefined1 *)(DAT_08006818 + 3));
    }
    FUN_08006748();
    FUN_080099c0(&local_10,4);
  }
  return;
}


