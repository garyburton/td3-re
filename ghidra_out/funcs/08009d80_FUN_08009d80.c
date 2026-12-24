// 08009d80 FUN_08009d80

void FUN_08009d80(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  
  piVar3 = DAT_08009dd0;
  iVar2 = DAT_08009dcc;
  iVar1 = DAT_08009dc8;
  iVar4 = *(int *)(DAT_08009dc4 + 0x34);
  uVar5 = *(uint *)(DAT_08009dcc + 0x10);
  while (300U - iVar4 != uVar5) {
    if (*piVar3 == 0) {
      FUN_08009b00(*(undefined1 *)(iVar1 + uVar5));
    }
    else {
      FUN_08003144();
    }
    uVar5 = (*(int *)(iVar2 + 0x10) + 1U) % 300;
    *(uint *)(iVar2 + 0x10) = uVar5;
  }
  return;
}


