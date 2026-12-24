// 08007d90 FUN_08007d90

void FUN_08007d90(undefined1 param_1)

{
  undefined4 local_8;
  
  local_8._0_1_ = (undefined1)DAT_08007dc4;
  local_8._3_1_ = (undefined1)((uint)DAT_08007dc4 >> 0x18);
  local_8 = CONCAT13(local_8._3_1_,CONCAT12(param_1,CONCAT11(*DAT_08007dc8,(undefined1)local_8))) |
            0x8000;
  FUN_080099c0(&local_8,4);
  *DAT_08007dcc = 0;
  FUN_08009dd4((int)&local_8 + 1,3);
  return;
}


