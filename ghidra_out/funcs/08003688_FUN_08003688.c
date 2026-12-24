// 08003688 FUN_08003688

void FUN_08003688(void)

{
  int *piVar1;
  uint *puVar2;
  undefined1 uVar3;
  int iVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  
  puVar2 = DAT_0800379c;
  iVar4 = DAT_08003798;
  if (*DAT_08003794 == 0) {
    piVar1 = (int *)(DAT_08003798 + 0x18);
    uVar3 = *(undefined1 *)(DAT_08003798 + 1);
    if (*piVar1 == 0) {
      if (*(int *)(DAT_08003798 + 0x1c) == 0) {
        FUN_080074f0(uVar3);
      }
      else {
        puVar2 = (uint *)(DAT_08003798 + 4);
        *(int *)(DAT_08003798 + 0x1c) = *(int *)(DAT_08003798 + 0x1c) + -1;
        *(uint *)(iVar4 + 4) = *puVar2 & 0xfffffffc;
      }
      FUN_08008694();
      FUN_08004014();
      FUN_08007b7c();
      FUN_08006b3c(*DAT_080037c0);
      FUN_0800818c();
      uVar7 = *(uint *)(iVar4 + 4);
    }
    else {
      *(undefined4 *)(DAT_08003798 + 4) = 0;
      *(int *)(iVar4 + 0x18) = *piVar1 + -1;
      FUN_080074f0(uVar3);
      uVar7 = *(uint *)(iVar4 + 4);
      if (*(char *)(iVar4 + 2) == '\x02') {
        if (*DAT_080037ac == 0) {
          FUN_08006cc4(*DAT_080037b4 + 1);
          uVar6 = *(uint *)(iVar4 + 4) | 0x20;
        }
        else {
          FUN_08006cc4(*DAT_080037b0 + 1);
          uVar6 = *(uint *)(iVar4 + 4) | 0x40;
        }
        uVar7 = uVar7 | uVar6 | 0x10000;
        *(uint *)(iVar4 + 4) = uVar6 | 0x10000;
      }
      else if (*(char *)(iVar4 + 2) == '\x03') {
        uVar6 = FUN_080084a8();
        uVar7 = uVar7 | uVar6;
      }
      if (*(int *)(iVar4 + 0x18) == 0) {
        *DAT_080037b8 = 0;
        *(undefined4 *)(DAT_080037bc + 0x34) = 0;
        *(uint *)(iVar4 + 4) = *(uint *)(iVar4 + 4) & 0xfffeffff;
      }
    }
  }
  else {
    *(undefined4 *)(DAT_08003798 + 0x18) = 0;
    pcVar5 = DAT_080037a4;
    uVar6 = *puVar2;
    if (uVar6 < 0x1a) {
      uVar7 = *(uint *)(DAT_080037a0 + uVar6 * 4);
      *(uint *)(iVar4 + 4) = uVar7;
      if ((*pcVar5 != '\0') && (uVar6 == 0x18)) {
        *DAT_080037a8 = *DAT_080037a8 ^ 0x20;
      }
    }
    else {
      uVar6 = *(uint *)(iVar4 + 0x28);
      if (uVar6 < 0x19) {
        uVar7 = 1;
      }
      else if (uVar6 < 0x32) {
        uVar7 = 2;
      }
      else {
        uVar7 = 3;
      }
      if (uVar6 < 0x4b) {
        *(uint *)(iVar4 + 0x28) = uVar6 + 1;
      }
      else {
        *(undefined4 *)(iVar4 + 0x28) = 0;
      }
    }
  }
  if (*(uint *)(iVar4 + 0x24) == uVar7) {
    return;
  }
  *(uint *)(iVar4 + 0x24) = uVar7;
  FUN_08006008(uVar7);
  return;
}


