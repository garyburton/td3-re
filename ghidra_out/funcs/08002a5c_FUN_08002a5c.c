// 08002a5c FUN_08002a5c

uint FUN_08002a5c(void)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  
  puVar1 = DAT_08002a8c;
  puVar3 = (uint *)DAT_08002a8c[1];
  puVar5 = (uint *)((int *)*DAT_08002a8c + 1);
  uVar2 = *puVar3 + *(int *)*DAT_08002a8c;
  puVar4 = puVar3 + 1;
  *puVar3 = uVar2;
  if (puVar1 <= puVar5) {
    puVar5 = puVar1 + -0x37;
  }
  if (puVar1 <= puVar4) {
    puVar4 = puVar1 + -0x37;
  }
  *puVar1 = (uint)puVar5;
  puVar1[1] = (uint)puVar4;
  return uVar2 & 0x7fffffff;
}


