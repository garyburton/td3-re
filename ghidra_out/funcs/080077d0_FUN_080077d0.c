// 080077d0 FUN_080077d0

void FUN_080077d0(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar2 = DAT_080077fc;
  piVar1 = DAT_080077f8;
  if (*DAT_080077f8 == 0) {
    DAT_080077fc[1] = DAT_080077fc[2];
    return;
  }
  *DAT_080077fc = 1;
  iVar3 = piVar1[2];
  puVar2[1] = iVar3;
  puVar2[2] = iVar3;
  puVar2[3] = piVar1[3];
  *(char *)(puVar2 + 4) = (char)piVar1[4];
  *piVar1 = 0;
  return;
}


