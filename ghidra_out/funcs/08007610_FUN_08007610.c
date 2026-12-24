// 08007610 FUN_08007610

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007610(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  char cVar7;
  char cVar8;
  
  iVar1 = DAT_0800766c;
  uVar4 = param_1 - 0xc;
  if (0x30 < uVar4) {
    uVar4 = 0x30;
  }
  uVar4 = (uint)*(ushort *)(DAT_0800766c + uVar4 * 2);
  puVar6 = (uint *)(DAT_0800766c + 100);
  *DAT_08007670 = uVar4;
  uVar5 = *DAT_08007674;
  if (uVar5 < 0x10000) {
    if (uVar5 < uVar4) {
      param_1 = uVar4 - uVar5;
    }
    uVar4 = *puVar6;
    cVar8 = param_1 <= uVar4;
    if (!(bool)cVar8 || uVar4 == param_1) goto LAB_0800764e;
  }
  else {
    param_1 = (uVar4 + uVar5) - 0x10000;
    cVar8 = param_1 <= *(uint *)(iVar1 + 0x74);
    uVar4 = *(uint *)(iVar1 + 0x74);
    if ((bool)cVar8) goto LAB_0800764e;
  }
  param_1 = uVar4;
LAB_0800764e:
  if (*DAT_08007678 == 0) {
    _DAT_48000028 = 8;
    _DAT_40000034 = param_1;
    return;
  }
  *DAT_08007678 = 0;
  iVar1 = DAT_0800834c;
  cVar7 = '\x01';
  if (*DAT_08008348 == '\0') {
    uVar2 = FUN_0800d3a4(_DAT_40000034);
    *(undefined4 *)(iVar1 + 4) = uVar2;
    uVar3 = FUN_0800d3a4(param_1);
    *(undefined4 *)(iVar1 + 8) = uVar3;
    FUN_0800d2fc(uVar2,uVar3);
    if (cVar7 == '\0') {
      FUN_0800d5cc(*(undefined4 *)(iVar1 + 4),*(undefined4 *)(iVar1 + 8));
      if (cVar8 == '\0') {
        *(undefined4 *)(iVar1 + 0x10) = 0;
      }
      else {
        *(undefined4 *)(iVar1 + 0x10) = 1;
      }
      *(undefined4 *)(iVar1 + 0xc) = 1;
    }
    else {
      *(undefined4 *)(iVar1 + 0xc) = 0;
    }
  }
  else {
    _DAT_48000018 = 8;
    _DAT_40000034 = param_1;
  }
  return;
}


