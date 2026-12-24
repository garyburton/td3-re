// 08005e74 FUN_08005e74

void FUN_08005e74(uint param_1)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  iVar5 = DAT_08008498;
  if ((*DAT_08005ebc == 0 && *DAT_08005ec0 == 0) && *DAT_08005ec4 == 0) {
    if (*(int *)(DAT_08005ec8 + 0x34) != 0) {
      if (param_1 < 4) {
        *(char *)(DAT_08008498 + 0x44) = (char)param_1;
        iVar7 = iVar5 + 0x44;
        uVar6 = 0x308b;
      }
      else {
        *(char *)(DAT_08008498 + 0x45) = (char)param_1 + -4;
        iVar7 = iVar5 + 0x45;
        uVar6 = 0x308a;
      }
      FUN_08003b06(uVar6,iVar7,1);
      FUN_08009e94();
      if (*(char *)(iVar5 + 0x44) == '\0') {
        FUN_08008294();
        FUN_08008a88();
      }
      else {
        FUN_0800befc(DAT_0800849c);
        *DAT_080084a0 = 1;
      }
      puVar2 = DAT_080084a4;
      *(undefined4 *)(iVar5 + 0x38) = 0x14;
      *puVar2 = 0x96;
      return;
    }
    if (((*DAT_08005ed0 != 0 || *DAT_08005ecc != '\0') && (*DAT_08005ecc != '\x01')) &&
       (FUN_08007a90(), puVar1 = DAT_08003900, *DAT_08005ed4 != 0)) {
      if (*DAT_080038fc == 0) {
        uVar3 = 0;
        do {
          uVar4 = uVar3 + 1;
          puVar1[uVar3 + 1] = 0x18;
          puVar1[uVar3 + 0x11] = 0;
          puVar1[uVar3 + 0x21] = 0;
          uVar3 = uVar4;
        } while (uVar4 < 0x10);
        *puVar1 = 1;
        puVar1[0x31] = 0;
        puVar1[0x32] = 0x10;
        *(undefined2 *)(puVar1 + 0x36) = 0xffff;
        iVar5 = DAT_08003904;
        *(undefined2 *)(puVar1 + 0x34) = 0;
        iVar5 = FUN_08004c90(*(undefined4 *)(DAT_08003908 + 4),*DAT_0800390c,
                             *(undefined4 *)(iVar5 + 4),puVar1,unaff_r4,unaff_lr);
        if (iVar5 == 0) {
          uVar6 = FUN_08006f60();
          FUN_08003b06(uVar6,DAT_08003900,0x38);
          return;
        }
      }
      return;
    }
  }
  return;
}


