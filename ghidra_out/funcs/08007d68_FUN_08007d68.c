// 08007d68 FUN_08007d68

void FUN_08007d68(undefined1 param_1)

{
  undefined4 local_8;
  
  local_8._2_2_ = (undefined2)((uint)DAT_08007d8c >> 0x10);
  local_8._0_1_ = (undefined1)DAT_08007d8c;
  local_8 = CONCAT22(local_8._2_2_,CONCAT11(param_1,(undefined1)local_8)) | 0xb000;
  FUN_080099c0(&local_8,4);
  FUN_08009dd4((int)&local_8 + 1,3);
  return;
}


