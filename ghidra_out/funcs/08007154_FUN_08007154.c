// 08007154 FUN_08007154

void FUN_08007154(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_08007170;
  *DAT_08007170 = 0;
  puVar1[1] = 1;
  *(undefined4 *)(puVar1 + 4) = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  *(undefined4 *)(puVar1 + 0xc) = 0;
  *(undefined4 *)(puVar1 + 0x10) = 0;
  puVar1[0x14] = 2;
  *(undefined4 *)(puVar1 + 0x18) = 0;
  *(undefined4 *)(puVar1 + 0x1c) = 0;
  return;
}


