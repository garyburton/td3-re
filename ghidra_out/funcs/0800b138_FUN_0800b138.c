// 0800b138 FUN_0800b138

void FUN_0800b138(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,uint param_6,uint param_7,undefined4 param_8,uint param_9)

{
  int iVar1;
  uint uVar2;
  uint extraout_r2;
  char extraout_r3;
  
  FUN_0800b0c0();
  iVar1 = DAT_0800b1b4 + param_1 * 0x14;
  *(undefined4 *)(iVar1 + 0x10) = param_2;
  *(undefined4 *)(iVar1 + 0x14) = param_5;
  *(undefined4 *)(iVar1 + 0xc) = param_8;
  *(uint *)(iVar1 + 8) = extraout_r2 | param_6 | param_9 | *(uint *)(iVar1 + 8) & 0xffffc0ff;
  if (extraout_r3 == '\x01') {
    uVar2 = *(uint *)(iVar1 + 8) | 0x40;
  }
  else {
    uVar2 = *(uint *)(iVar1 + 8) & 0xffffffbf;
  }
  *(uint *)(iVar1 + 8) = uVar2;
  if ((param_7 & 0xff) == 1) {
    uVar2 = *(uint *)(iVar1 + 8) | 0x80;
  }
  else {
    uVar2 = *(uint *)(iVar1 + 8) & 0xffffff7f;
  }
  *(uint *)(iVar1 + 8) = uVar2;
  if ((param_7 & 0xffff) >> 8 == 0) {
    uVar2 = *(uint *)(iVar1 + 8) & 0xffffffef;
  }
  else {
    uVar2 = *(uint *)(iVar1 + 8) | 0x10;
  }
  *(uint *)(iVar1 + 8) = uVar2;
  return;
}


