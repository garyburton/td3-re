// 08006690 FUN_08006690

void FUN_08006690(undefined1 param_1)

{
  undefined4 local_8;
  
  local_8._0_1_ = (undefined1)DAT_080066bc;
  local_8._3_1_ = (undefined1)((uint)DAT_080066bc >> 0x18);
  local_8 = CONCAT13(local_8._3_1_,CONCAT12(param_1,CONCAT11(*DAT_080066c0,(undefined1)local_8))) |
            0x8000;
  FUN_080099c0(&local_8,4);
  FUN_08009dd4((int)&local_8 + 1,3);
  return;
}


