// 0800ac78 FUN_0800ac78

void FUN_0800ac78(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = DAT_0800acd8;
  *DAT_0800acd8 = 0xa5;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0xc;
  puVar1[4] = 2;
  puVar1[5] = 2;
  puVar1[10] = 2;
  puVar1[7] = 0;
  puVar1[8] = 1;
  puVar1[0xb] = 0;
  puVar1[9] = 0x60;
  *DAT_0800acdc = 0;
  *DAT_0800ace0 = 0;
  *DAT_0800ace4 = 0xc;
  *DAT_0800ace8 = 2;
  *DAT_0800acec = 2;
  iVar2 = DAT_0800acf0;
  *(undefined1 *)(DAT_0800acf0 + 0x45) = 2;
  *DAT_0800acf4 = 0;
  *(undefined1 *)(iVar2 + 0x47) = 1;
  *(undefined1 *)(iVar2 + 0x44) = 0;
  puVar1 = DAT_0800acd8;
  *DAT_0800acf8 = 0x60;
  FUN_08003b06(0x3080,puVar1,0xc);
  return;
}


