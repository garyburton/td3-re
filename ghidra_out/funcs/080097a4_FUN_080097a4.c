// 080097a4 FUN_080097a4

void FUN_080097a4(void)

{
  bool bVar1;
  bool bVar2;
  uint *puVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  iVar8 = 0;
  bVar2 = true;
  bVar1 = false;
  FUN_08002e70();
  FUN_08008764();
  FUN_080074f0(1);
  puVar3 = DAT_080098fc;
  *DAT_080098fc = *DAT_080098fc | 0x2000;
  FUN_08007610(0x21);
  *DAT_08009900 = 0x20;
  iVar5 = DAT_08009904;
  *(undefined1 *)(DAT_08009904 + 0x68) = 1;
  do {
    do {
      do {
      } while (*DAT_08009908 == 0);
      iVar9 = iVar9 + 1;
      *DAT_08009908 = 0;
    } while (iVar9 != 5);
    uVar6 = *puVar3;
    iVar9 = 0;
    iVar8 = iVar8 + 1;
    FUN_08005c08();
    if (*(char *)(iVar5 + 0x68) == '\x03') {
      *(undefined1 *)(iVar5 + 0x68) = 1;
      FUN_08007610(0x21);
      *puVar3 = *puVar3 & 0xfffffcff;
    }
    if (*(char *)(iVar5 + 0x88) == '\x03') {
      *(undefined1 *)(iVar5 + 0x88) = 1;
      FUN_08007610(0x15);
      *puVar3 = *puVar3 & 0xfffffeff | 0x200;
    }
    if (*(char *)(iVar5 + 0x90) == '\x03') {
      *(undefined1 *)(iVar5 + 0x90) = 1;
      FUN_08007610(0x2d);
      *puVar3 = *puVar3 & 0xfffffdff | 0x100;
    }
    if (*(char *)(iVar5 + 0x98) == '\x03') {
      bVar1 = false;
      *(undefined1 *)(iVar5 + 0x98) = 1;
      bVar2 = (bool)(bVar2 ^ 1);
      iVar8 = 0;
    }
    puVar4 = DAT_08009900;
    if (*(char *)(iVar5 + 0xa8) == '\x03') {
      *(undefined1 *)(iVar5 + 0xa8) = 1;
      puVar4[4] = 0x20;
      FUN_08007610(0x21);
      bVar2 = false;
      *puVar3 = *puVar3 & 0xfffffcff;
      bVar1 = true;
      FUN_080034d8(0x1e);
      *DAT_08009900 = 0x20;
LAB_0800987c:
      uVar7 = *puVar3 & 0xffffffbf | 0x20;
    }
    else {
      if (bVar1) goto LAB_0800987c;
      if (bVar2) {
        if (iVar8 == 4) {
          DAT_08009900[4] = 0x20;
        }
        else if (iVar8 == 9) {
          *DAT_08009900 = 0x20;
          iVar8 = 0;
        }
        uVar7 = *puVar3 | 0x40;
      }
      else {
        DAT_08009900[4] = 0x20;
        iVar8 = 0;
        uVar7 = *puVar3 & 0xffffffbf;
      }
      *puVar3 = uVar7;
      uVar7 = uVar7 & 0xffffffdf;
    }
    *puVar3 = uVar7;
    FUN_08006008(uVar6);
  } while( true );
}


