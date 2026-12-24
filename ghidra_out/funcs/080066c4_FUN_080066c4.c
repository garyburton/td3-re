// 080066c4 FUN_080066c4

void FUN_080066c4(undefined1 param_1)

{
  undefined4 local_8;
  
  local_8._0_1_ = (undefined1)DAT_080066f0;
  local_8._3_1_ = (undefined1)((uint)DAT_080066f0 >> 0x18);
  local_8 = CONCAT13(local_8._3_1_,CONCAT12(param_1,CONCAT11(*DAT_080066f4,(undefined1)local_8))) |
            0x9000;
  FUN_080099c0(&local_8,4);
  FUN_08009dd4((int)&local_8 + 1,3);
  return;
}


