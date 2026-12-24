// 080032dc FUN_080032dc

void FUN_080032dc(void)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int extraout_r2;
  int extraout_r2_00;
  
  pbVar2 = DAT_0800336c;
  bVar1 = DAT_0800336c[1];
  uVar5 = DAT_08003370 * (uint)*DAT_0800336c;
  uVar3 = *(uint *)(DAT_0800336c + 0x1c);
  if (bVar1 == 0) {
    if (uVar3 == uVar5) {
LAB_08003318:
      FUN_080031f4();
      goto LAB_0800331c;
    }
    if (uVar3 < uVar5) {
      iVar4 = FUN_08004004(uVar5,uVar3);
      if (iVar4 == 0) {
        iVar4 = (uint)(extraout_r2 - *(int *)(pbVar2 + 0x1c)) / *(uint *)(pbVar2 + 0x18) +
                *(int *)(pbVar2 + 0x24);
      }
      else {
        pbVar2[1] = 2;
        iVar4 = *(int *)(pbVar2 + 0x24) + 1;
      }
    }
    else {
      iVar4 = FUN_08004004(uVar3,uVar5);
      if (iVar4 == 0) {
        iVar4 = *(int *)(pbVar2 + 0x24) -
                (uint)(*(int *)(pbVar2 + 0x1c) - extraout_r2_00) / *(uint *)(pbVar2 + 0x18);
      }
      else {
        pbVar2[1] = 1;
        iVar4 = *(int *)(pbVar2 + 0x24) + -1;
      }
    }
  }
  else if (bVar1 == 1) {
    if (uVar3 <= uVar5) goto LAB_08003318;
    iVar4 = *(int *)(DAT_0800336c + 0x24) + -1;
  }
  else {
    if (bVar1 != 2) goto LAB_0800331c;
    if (uVar5 <= uVar3) goto LAB_08003318;
    iVar4 = *(int *)(DAT_0800336c + 0x24) + 1;
  }
  *(int *)(pbVar2 + 0x24) = iVar4;
  FUN_08004344(iVar4,0x3f,1);
LAB_0800331c:
  *(undefined4 *)(pbVar2 + 0x20) = *(undefined4 *)(pbVar2 + 0x1c);
  return;
}


