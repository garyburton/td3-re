// 08006748 FUN_08006748

void FUN_08006748(void)

{
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  uStack_c = DAT_0800677c;
  local_10._2_2_ = (undefined2)((uint)DAT_08006778 >> 0x10);
  local_10._0_1_ = (undefined1)DAT_08006778;
  local_10 = CONCAT22(local_10._2_2_,CONCAT11(*DAT_08006780,(undefined1)local_10)) | 0xb000;
  local_8 = DAT_08006784;
  FUN_080099c0(&local_10,8);
  FUN_08009dd4(&local_8,4);
  return;
}


