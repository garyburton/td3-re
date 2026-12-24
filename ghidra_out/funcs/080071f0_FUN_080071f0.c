// 080071f0 FUN_080071f0

void FUN_080071f0(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  
  puVar2 = DAT_08007228;
  puVar1 = DAT_08007224;
  *DAT_08007228 = *DAT_08007224;
  puVar2[1] = puVar1[1];
  *(undefined4 *)(puVar2 + 4) = *(undefined4 *)(puVar1 + 4);
  *(undefined4 *)(puVar2 + 8) = *(undefined4 *)(puVar1 + 8);
  *(undefined4 *)(puVar2 + 0xc) = *(undefined4 *)(puVar1 + 0xc);
  *(undefined4 *)(puVar2 + 0x10) = *(undefined4 *)(puVar1 + 0x10);
  puVar2[0x14] = puVar1[0x14];
  *(undefined4 *)(puVar2 + 0x18) = *(undefined4 *)(puVar1 + 0x18);
  *(undefined4 *)(puVar2 + 0x1c) = *(undefined4 *)(puVar1 + 0x1c);
  FUN_08003b06(0x3000,puVar2,0x24);
  return;
}


