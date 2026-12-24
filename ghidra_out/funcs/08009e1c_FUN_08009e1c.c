// 08009e1c FUN_08009e1c

void FUN_08009e1c(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 local_20;
  
  piVar2 = DAT_08009e8c;
  iVar1 = DAT_08009e88;
  uVar4 = 0;
  iVar5 = DAT_08009e88 + 0xc;
  local_20 = 0;
  while (iVar3 = FUN_0800aabc((int)&local_20 + uVar4), iVar3 != 0) {
    uVar4 = uVar4 + 1;
    if (3 < uVar4) {
      uVar4 = 0;
      if (*(uint *)(iVar1 + 8) < 0xc4) {
        iVar3 = FUN_0800aa40(&local_20,*(uint *)(iVar1 + 8) + iVar5,DAT_08009e88 + 8);
        if (iVar3 != 0) {
          *(undefined4 *)(iVar1 + 4) = *(undefined4 *)(iVar1 + 8);
          *(undefined4 *)(iVar1 + 8) = 0;
          FUN_08009fa8();
          if ((*DAT_08009e90 == '\0') && (*piVar2 == 0)) {
            FUN_08009dd4(iVar5,*(undefined4 *)(iVar1 + 4));
          }
          *piVar2 = 0;
        }
      }
      else {
        *(undefined4 *)(iVar1 + 8) = 0;
      }
    }
  }
  return;
}


