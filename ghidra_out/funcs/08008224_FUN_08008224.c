// 08008224 FUN_08008224

void FUN_08008224(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_08003920();
  puVar2 = DAT_08008250;
  iVar1 = DAT_0800824c;
  *(undefined4 *)(DAT_0800824c + 0xc) = 0;
  *puVar2 = 1;
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 1;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  *(undefined4 *)(iVar1 + 0x2c) = *DAT_08008254;
  FUN_08008004();
  return;
}


