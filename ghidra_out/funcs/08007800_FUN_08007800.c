// 08007800 FUN_08007800

void FUN_08007800(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_0800781c;
  iVar1 = DAT_08007818;
  *(undefined4 *)(DAT_0800781c + 4) = *(undefined4 *)(DAT_08007818 + 4);
  *(undefined4 *)(iVar2 + 8) = *(undefined4 *)(iVar1 + 8);
  *(undefined4 *)(iVar2 + 0xc) = *(undefined4 *)(iVar1 + 0xc);
  *(undefined1 *)(iVar2 + 0x10) = *(undefined1 *)(iVar1 + 0x10);
  return;
}


