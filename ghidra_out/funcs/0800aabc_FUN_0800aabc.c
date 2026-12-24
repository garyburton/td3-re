// 0800aabc FUN_0800aabc

undefined4 FUN_0800aabc(undefined1 *param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0800aae0;
  if (DAT_0800aae0[1] == *DAT_0800aae0) {
    return 0;
  }
  *param_1 = *(undefined1 *)(DAT_0800aae4 + *DAT_0800aae0);
  *puVar1 = (ushort)*puVar1 + 1 & 0x3ff;
  return 1;
}


