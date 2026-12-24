// 080081ac FUN_080081ac

void FUN_080081ac(int param_1)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  
  FUN_080041a8();
  iVar3 = DAT_0800820c;
  puVar2 = DAT_08008208;
  if (param_1 == 0) {
    *(undefined4 *)(DAT_0800820c + 0x14) = 0;
    *(undefined4 *)(iVar3 + 8) = 0;
  }
  else {
    *(undefined4 *)(DAT_0800820c + 0x30) = *DAT_08008208;
  }
  iVar7 = DAT_08008210;
  *(undefined4 *)(iVar3 + 0x28) = 0;
  iVar4 = DAT_08008214;
  *(undefined4 *)(iVar7 + 0xc) = 0;
  *(undefined4 *)(iVar3 + 0x10) = 0;
  *puVar2 = 0;
  piVar6 = DAT_0800821c;
  piVar5 = DAT_08008218;
  *(undefined4 *)(iVar4 + 0x30) = 0;
  iVar7 = *piVar6;
  if (*piVar5 != iVar7) {
    *piVar5 = iVar7;
    piVar5[1] = piVar6[1];
    FUN_08003910();
  }
  *DAT_08008220 = *DAT_08008220 & 0xfffffffb;
  cVar1 = *(char *)(iVar4 + 0x44);
  if ((cVar1 == '\0') || (cVar1 == '\x03')) {
    *(undefined4 *)(iVar3 + 0x54) = 0;
    *(undefined4 *)(iVar3 + 0x48) = 1;
  }
  return;
}


