// 08007e04 FUN_08007e04

void FUN_08007e04(char param_1,undefined1 param_2)

{
  undefined4 *puVar1;
  undefined4 local_8;
  
  *DAT_08007e44 = param_1 + '\f';
  puVar1 = DAT_08007e4c;
  *DAT_08007e48 = param_2;
  *puVar1 = 1;
  local_8._0_1_ = (undefined1)DAT_08007e50;
  local_8 = CONCAT13(param_2,CONCAT12(param_1 + '\f',CONCAT11(*DAT_08007e54,(undefined1)local_8))) |
            0x9000;
  FUN_080099c0(&local_8,4);
  FUN_08009dd4((int)&local_8 + 1,3);
  return;
}


