// 08007c28 FUN_08007c28

void FUN_08007c28(uint param_1)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = DAT_08007c68;
  puVar2 = DAT_08007c64;
  iVar1 = DAT_08007c60;
  *(uint *)(DAT_08007c60 + 4) = param_1;
  if (param_1 < 8) {
    *(undefined1 *)(iVar1 + 0x10) = 0;
    *(undefined1 *)(iVar3 + 0x10) = 0;
    *puVar2 = 0;
  }
  else {
    *(undefined1 *)(iVar1 + 0x10) = 1;
    *(undefined1 *)(iVar3 + 0x10) = 1;
    *puVar2 = 1;
    *(uint *)(iVar1 + 4) = param_1 - 8;
    param_1 = *(int *)(iVar3 + 4) - 8;
  }
  *(uint *)(iVar3 + 4) = param_1;
  uVar4 = *(undefined4 *)(iVar1 + 4);
  *(undefined4 *)(iVar1 + 8) = uVar4;
  *(undefined4 *)(iVar3 + 8) = uVar4;
  *(undefined4 *)(iVar1 + 0xc) = uVar4;
  *(undefined4 *)(iVar3 + 0xc) = uVar4;
  return;
}


