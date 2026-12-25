// 0800c988 FUN_0800c988

void FUN_0800c988(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uStack_8;
  
  puVar1 = &uStack_8;
  uStack_8 = 0;
  if (*(short *)(param_2 + 6) != 1) {
LAB_0800c994:
    FUN_0800c68c();
    return;
  }
  if (*(char *)(param_1 + 0xd) != '\x02') {
    if (*(char *)(param_1 + 0xd) != '\x03') goto LAB_0800c994;
    puVar1 = (undefined4 *)(param_1 + 0xc);
  }
  FUN_0800c5e8(param_1,puVar1,1);
  return;
}


