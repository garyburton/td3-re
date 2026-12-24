// 08003060 FUN_08003060

void FUN_08003060(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  if (*DAT_08003088 != 0) {
    FUN_08003920();
    iVar2 = DAT_08003090;
    iVar1 = DAT_0800308c;
    uVar3 = 0;
    do {
      *(undefined1 *)(iVar2 + uVar3) = *(undefined1 *)(iVar1 + uVar3);
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x38);
    *(undefined4 *)(DAT_08003094 + 0x10) = 1;
  }
  return;
}


