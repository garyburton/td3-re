// 08008004 FUN_08008004

void FUN_08008004(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  
  puVar4 = DAT_080080c4;
  iVar3 = DAT_080080c0;
  iVar2 = DAT_080080bc;
  uVar5 = 1 << (uint)*(byte *)(DAT_080080c0 + 8);
  if ((*(ushort *)(DAT_080080bc + 0x36) & uVar5) == 0) {
    if ((*(ushort *)(DAT_080080bc + 0x34) & uVar5) != 0) {
      iVar6 = *(int *)(DAT_080080c0 + 0x2c);
      bVar1 = *(byte *)(*(int *)(DAT_080080c0 + 0x14) + DAT_080080bc + 1);
      FUN_0800767c();
      puVar8 = DAT_080080c4 + -4;
      if (*(char *)(*(int *)(iVar3 + 0x14) + iVar2 + 0x11) == '\0') {
        *puVar8 = 8;
        uVar7 = 0x50;
      }
      else {
        *puVar4 = 8;
        uVar7 = 0x70;
      }
      if (*(int *)(DAT_080080c8 + 0x30) == 0) {
        *puVar8 = 0x20;
      }
      else {
        *puVar4 = 0x20;
      }
      if (*(int *)(iVar3 + 0x28) == 0) {
        FUN_08007e04((bVar1 & 0x7f) + iVar6,uVar7);
      }
      else {
        FUN_08007e58();
        *(undefined4 *)(iVar3 + 0x28) = 0;
      }
      if (*(char *)(iVar2 + *(int *)(iVar3 + 0x14) + 0x21) == '\0') {
        *(undefined4 *)(iVar3 + 0x28) = 0;
      }
      else {
        *(undefined4 *)(iVar3 + 0x28) = 1;
      }
      *(int *)(iVar3 + 0x14) = *(int *)(iVar3 + 0x14) + 1;
    }
  }
  else {
    *DAT_080080c4 = 0x20;
    *(undefined4 *)(iVar3 + 0x28) = 0;
  }
  FUN_08006170();
  if (*(uint *)(iVar3 + 8) < *(byte *)(iVar2 + 0x32) - 1) {
    *(uint *)(iVar3 + 8) = *(uint *)(iVar3 + 8) + 1;
    return;
  }
  FUN_080080cc();
  return;
}


