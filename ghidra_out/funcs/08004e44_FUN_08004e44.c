// 08004e44 FUN_08004e44

void FUN_08004e44(uint param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  puVar1 = DAT_08004eb4;
  if (*DAT_08004eb0 == '\x03') {
    if (*DAT_08004ec0 != '\x01') {
      return;
    }
    uVar3 = DAT_08004eb4[1];
    *(uint *)(DAT_08004ec4 + uVar3 * 4) = param_1 | DAT_08004eb4[2] << 8;
    *puVar1 = param_1;
    puVar1[1] = uVar3 + 1;
    *DAT_08004ec8 = 1;
    FUN_080075e0();
    FUN_080041d4();
    FUN_08006bb4(param_1 - 1 & 0xff);
    FUN_080066c4((param_1 - 1) + ((byte)puVar1[2] - 1) * 0xc + 0x18 & 0xff);
    puVar2 = DAT_08004ecc;
  }
  else {
    if (*DAT_08004eb8 == 0) {
      return;
    }
    DAT_08004eb4[3] = param_1 - 1;
    puVar2 = DAT_08004ebc;
  }
  *puVar2 = 1;
  return;
}


