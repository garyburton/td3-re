// 08004ed0 FUN_08004ed0

void FUN_08004ed0(uint param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int unaff_r7;
  
  puVar1 = DAT_08004f58;
  iVar3 = DAT_08004f54;
  if (*DAT_08004f4c != '\x01') {
    return;
  }
  if (*DAT_08004f50 != '\x03') {
    return;
  }
  for (uVar4 = 0; uVar4 < (uint)DAT_08004f58[1]; uVar4 = uVar4 + 1) {
    if (*(byte *)(DAT_08004f54 + uVar4 * 4) == param_1) {
      unaff_r7 = 1;
      FUN_08006690(param_1 + ((*(ushort *)(DAT_08004f54 + uVar4 * 4) >> 8) + 0x3f) * 0xc + 0x17 &
                   0xff);
      break;
    }
  }
  uVar2 = puVar1[1];
  for (; uVar4 < uVar2; uVar4 = uVar4 + 1) {
    *(undefined4 *)(iVar3 + uVar4 * 4) = *(undefined4 *)(iVar3 + uVar4 * 4 + 4);
  }
  if (unaff_r7 == 0) {
    iVar3 = puVar1[1];
  }
  else {
    if (uVar2 == 0) goto LAB_08004f3a;
    iVar3 = uVar2 - 1;
    puVar1[1] = iVar3;
  }
  if (iVar3 != 0) {
    return;
  }
LAB_08004f3a:
  FUN_080041a8();
  *puVar1 = 0;
  return;
}


