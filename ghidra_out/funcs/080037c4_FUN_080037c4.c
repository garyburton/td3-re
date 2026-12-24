// 080037c4 FUN_080037c4

/* WARNING: Removing unreachable block (ram,0x080043fc) */
/* WARNING: Removing unreachable block (ram,0x08004400) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080037c4(void)

{
  byte bVar1;
  char *pcVar2;
  undefined4 *puVar3;
  byte *pbVar4;
  int iVar5;
  int *piVar6;
  
  puVar3 = DAT_080037fc;
  if ((DAT_080037fc[3] != 0) && (iVar5 = DAT_080037fc[3] + -1, DAT_080037fc[3] = iVar5, iVar5 == 0))
  {
    puVar3[2] = 0;
    FUN_08002fbc();
    FUN_080083ac();
  }
  if ((puVar3[1] == 0) || (iVar5 = puVar3[1] + -1, puVar3[1] = iVar5, iVar5 != 0)) {
    return;
  }
  *puVar3 = 0;
  FUN_08008f8c();
  piVar6 = DAT_08002fb0;
  if (*(char *)(DAT_08002f94 + 0xb0) != '\x04') {
    return;
  }
  bVar1 = *DAT_08002f98;
  if (bVar1 < 2) {
    if (*DAT_08002fa0 != 0) {
      if (bVar1 == 0) {
        *(undefined1 *)(DAT_08002fa8 + 0xfb) = *DAT_08002fa4;
        iVar5 = FUN_08009648();
        FUN_08003b06(iVar5 + 0xfb,DAT_08002fa4,1);
      }
      goto LAB_08002f86;
    }
    if (*(int *)(DAT_08002f9c + 0x14) == 0) goto LAB_08002f86;
    *DAT_08002fac = 0;
    iVar5 = 1;
  }
  else {
    if (((bVar1 != 3) || (*DAT_08002f9c != '\x01')) || (*(int *)(DAT_08002f9c + 8) == 0))
    goto LAB_08002f86;
    pcVar2 = DAT_08002f9c;
    pcVar2[8] = '\0';
    pcVar2[9] = '\0';
    pcVar2[10] = '\0';
    pcVar2[0xb] = '\0';
    if (*DAT_08002fb4 == 0) goto LAB_08002f86;
    iVar5 = *DAT_08002fb4 + -1;
    piVar6 = DAT_08002fb4;
  }
  *piVar6 = iVar5;
LAB_08002f86:
  pbVar4 = DAT_08004418;
  if (*(int *)(DAT_08004418 + 8) != 0 || *(int *)(DAT_08004418 + 4) != 0) {
    if (*DAT_08004418 < 5) {
      *DAT_08004418 = *DAT_08004418 + 1;
    }
    _DAT_40000034 = *(undefined4 *)(DAT_0800441c + (uint)*pbVar4 * 4 + -4);
  }
  return;
}


