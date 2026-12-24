// 08007e58 FUN_08007e58

void FUN_08007e58(char param_1,undefined1 param_2)

{
  undefined4 local_8;
  
  *DAT_08007e94 = param_1 + '\f';
  local_8._0_1_ = (undefined1)DAT_08007e98;
  local_8 = CONCAT13(param_2,CONCAT12(param_1 + '\f',CONCAT11(*DAT_08007e9c,(undefined1)local_8))) |
            0x9000;
  FUN_080099c0(&local_8,4);
  *DAT_08007ea0 = 1;
  FUN_08009dd4((int)&local_8 + 1,3);
  return;
}


