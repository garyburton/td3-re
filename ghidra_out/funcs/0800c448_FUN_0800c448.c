// 0800c448 FUN_0800c448

undefined4 FUN_0800c448(undefined4 *param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(DAT_0800c468 + param_2 * 0x1000);
  for (uVar1 = 0; uVar1 < param_3 + 3U >> 2; uVar1 = uVar1 + 1) {
    *puVar2 = *param_1;
    param_1 = param_1 + 1;
  }
  return 0;
}


