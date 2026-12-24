// 08002fbc FUN_08002fbc

void FUN_08002fbc(void)

{
  byte bVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  
  puVar4 = DAT_08009338;
  puVar3 = DAT_08009334;
  puVar2 = DAT_08003900;
  if (*DAT_08003014 == '\x04') {
    bVar1 = *DAT_08003018;
    if (bVar1 == 3) {
      if (*(int *)(DAT_08003020 + 0xc) == 0) {
        if ((*DAT_08003028 != 0) || (*DAT_0800301c == 0)) {
          *(undefined4 *)(DAT_08003020 + 0x10) = 1;
          return;
        }
        if (((*(char *)(DAT_08009328 + 0x44) != '\x03') || (1 < *(byte *)(DAT_08009328 + 0x45))) &&
           (*DAT_0800932c == 0)) {
          *(int *)(DAT_08009334 + 8) = *DAT_08009330 << 1;
          *(undefined4 *)(puVar3 + 4) = 1;
          *puVar4 = 0;
          *DAT_0800933c = 0xffff;
          iVar7 = DAT_08009340;
          *(undefined2 *)(DAT_08009340 + 0x36) = 0xffff;
          puVar4 = DAT_08009344;
          *(undefined2 *)(iVar7 + 0x34) = 0;
          *puVar4 = 0;
          *(undefined4 *)(DAT_08009348 + 0xc) = 0;
          *puVar3 = 0;
          if (*(char *)(iVar7 + 0x31) == '\0') {
            uVar8 = 4;
          }
          else {
            uVar8 = 6;
          }
          *(undefined4 *)(puVar3 + 0xc) = uVar8;
          FUN_080041a8();
          *DAT_0800934c = 8;
        }
        return;
      }
      if (*DAT_080038fc == 0) {
        uVar5 = 0;
        do {
          uVar6 = uVar5 + 1;
          puVar2[uVar5 + 1] = 0x18;
          puVar2[uVar5 + 0x11] = 0;
          puVar2[uVar5 + 0x21] = 0;
          uVar5 = uVar6;
        } while (uVar6 < 0x10);
        *puVar2 = 1;
        puVar2[0x31] = 0;
        puVar2[0x32] = 0x10;
        *(undefined2 *)(puVar2 + 0x36) = 0xffff;
        iVar7 = DAT_08003904;
        *(undefined2 *)(puVar2 + 0x34) = 0;
        iVar7 = FUN_08004c90(*(undefined4 *)(DAT_08003908 + 4),*DAT_0800390c,
                             *(undefined4 *)(iVar7 + 4));
        if (iVar7 == 0) {
          uVar8 = FUN_08006f60();
          FUN_08003b06(uVar8,DAT_08003900,0x38);
          return;
        }
      }
      return;
    }
    if (bVar1 < 2) {
      if (*DAT_0800301c == 0) {
        if (*(int *)(DAT_08003020 + 0x14) == 0) {
          *DAT_08003034 = 0;
          FUN_080034ac();
          return;
        }
        *DAT_0800302c = 1;
        *DAT_08003030 = 0;
        return;
      }
      if (bVar1 == 0) {
        *DAT_08003024 = 1;
      }
    }
  }
  return;
}


