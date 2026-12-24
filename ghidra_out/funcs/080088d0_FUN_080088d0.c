// 080088d0 FUN_080088d0

void FUN_080088d0(void)

{
  uint *puVar1;
  int iVar2;
  
  puVar1 = DAT_0800894c;
  *DAT_0800894c = *DAT_0800894c | 1;
  do {
  } while (-1 < (int)(*puVar1 << 0x1e));
  puVar1[1] = puVar1[1] & DAT_08008950;
  puVar1[1] = puVar1[1] & DAT_08008954;
  puVar1[1] = puVar1[1] & 0xff3fffff;
  puVar1[0xc] = puVar1[0xc] & DAT_08008958;
  *puVar1 = *puVar1 & DAT_0800895c;
  puVar1[0xb] = puVar1[0xb] & DAT_08008960;
  puVar1[0xc] = puVar1[0xc] & 0xfffffefc;
  puVar1[0xc] = puVar1[0xc] & 0xfffeffff;
  puVar1[0xc] = puVar1[0xc] & 0x7fffffff;
  puVar1[0xd] = puVar1[0xd] & 0xfffffffe;
  puVar1[0x30] = puVar1[0x30] & 0xfffeffff;
  puVar1[2] = 0;
  puVar1[0x33] = 0;
  puVar1 = DAT_0800bb14;
  iVar2 = 0;
  *DAT_0800bb14 = *DAT_0800bb14 | 0x10000;
  do {
    iVar2 = iVar2 + 1;
    if ((*puVar1 & 0x20000) != 0) break;
  } while (iVar2 != (int)puVar1 >> 0x13);
  if ((int)(*puVar1 << 0xe) < 0) {
    puVar1[1] = puVar1[1];
    puVar1[1] = puVar1[1] | 0x2000;
    puVar1[1] = puVar1[1] | 0x400;
    puVar1[1] = puVar1[1] & DAT_0800bb18;
    puVar1[0xb] = puVar1[0xb] & 0x3fffffff;
    puVar1[0xb] = puVar1[0xb] | 1;
    puVar1[1] = puVar1[1] | 0x250000;
    puVar1[0xb] = puVar1[0xb] | 0x80000000;
    *puVar1 = *puVar1 | 0x1000000;
    do {
    } while (-1 < (int)(*puVar1 << 6));
    puVar1[1] = puVar1[1] & 0xfffffffc;
    puVar1[1] = puVar1[1] | 2;
    do {
    } while (-1 < (int)(puVar1[1] << 0x1c));
  }
  return;
}


