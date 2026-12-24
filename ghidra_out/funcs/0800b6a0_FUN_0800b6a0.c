// 0800b6a0 FUN_0800b6a0

int FUN_0800b6a0(undefined2 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined8 uVar5;
  
  uVar2 = FUN_0800b2c0(0xf0000);
  uVar5 = FUN_0800b690(uVar2,uVar2);
  iVar1 = DAT_0800b714;
  iVar3 = (int)((ulonglong)uVar5 >> 0x20);
  if ((int)uVar5 == 6) {
    iVar3 = 5;
  }
  else if (iVar3 == 0) {
    *(uint *)(DAT_0800b714 + 0x10) = *(uint *)(DAT_0800b714 + 0x10) | 0x20;
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x40;
    iVar3 = FUN_0800b2c0(0xf0000);
    if (iVar3 == 0) {
      *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xffffffdf;
      *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x10;
      *DAT_0800b718 = param_1;
      iVar3 = FUN_0800b2c0(0xf0000);
      if (iVar3 == 4) {
        return 4;
      }
      uVar4 = *(uint *)(iVar1 + 0x10) & 0xffffffef;
    }
    else {
      if (iVar3 == 4) {
        return 4;
      }
      uVar4 = *(uint *)(iVar1 + 0x10) & 0xffffffdf;
    }
    *(uint *)(iVar1 + 0x10) = uVar4;
  }
  return iVar3;
}


