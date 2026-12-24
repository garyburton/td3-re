// 080034ac FUN_080034ac

void FUN_080034ac(void)

{
  byte bVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar2 = DAT_080034d4;
  bVar1 = *(byte *)(DAT_080034cc + (uint)*DAT_080034d0);
  uVar3 = (uint)(bVar1 >> 4);
  *DAT_080034d4 = uVar3;
  if (0xc < uVar3) {
    *puVar2 = 0;
  }
  FUN_08007c28(bVar1 & 0xf);
  return;
}


