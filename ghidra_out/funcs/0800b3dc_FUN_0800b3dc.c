// 0800b3dc FUN_0800b3dc

void FUN_0800b3dc(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = *(uint *)(param_1 + 0x20);
  uVar3 = *(uint *)(param_1 + 0x24);
  uVar1 = 0;
  do {
    if ((1 << (uVar1 & 0xff) & param_3) != 0) {
      uVar2 = uVar2 & ~(0xf << (uVar1 << 2 & 0xff)) | param_2 << (uVar1 << 2 & 0xff);
    }
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 8);
  uVar1 = 8;
  do {
    if ((1 << (uVar1 & 0xff) & param_3) != 0) {
      uVar4 = uVar1 * 4 - 0x20;
      uVar3 = uVar3 & ~(0xf << (uVar4 & 0xff)) | param_2 << (uVar4 & 0xff);
    }
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0x10);
  *(uint *)(param_1 + 0x20) = uVar2;
  *(uint *)(param_1 + 0x24) = uVar3;
  return;
}


