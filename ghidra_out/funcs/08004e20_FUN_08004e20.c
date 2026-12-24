// 08004e20 FUN_08004e20

void FUN_08004e20(void)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  iVar1 = DAT_08004e3c;
  uVar3 = 0;
  do {
    *(undefined4 *)(iVar1 + uVar3 * 4) = 0;
    puVar2 = DAT_08004e40;
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  *DAT_08004e40 = 0;
  puVar2[1] = 0;
  FUN_080041a8();
  return;
}


