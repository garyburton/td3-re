// 08003b20 FUN_08003b20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08003b20(void)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar4 = FUN_0800b244(0x400);
  if (iVar4 != 0) {
    FUN_0800b238(0x400);
    puVar3 = DAT_08003eb0;
    iVar2 = DAT_08003eac;
    iVar4 = DAT_08003b7c;
    if (*(char *)(DAT_08003b7c + 0x44) == '\x03') {
      if (_DAT_48000010 << 0x15 < 0) {
        if (*DAT_08003b80 == 0) {
          if (*DAT_08003ea8 == '\0') {
            *(undefined4 *)(DAT_08003eac + 0xc) = 0;
            *puVar3 = 1;
            *(undefined4 *)(iVar2 + 8) = 0;
            *(undefined4 *)(iVar2 + 0x10) = 1;
            *(undefined4 *)(iVar2 + 0x14) = 0;
            iVar4 = DAT_08003eb8;
            *(undefined4 *)(iVar2 + 0x2c) = *DAT_08003eb4;
            cVar1 = *(char *)(iVar4 + 0x44);
            if (cVar1 == '\x03') {
              *(undefined1 *)(iVar4 + 0x48) = 1;
              *(undefined4 *)(iVar2 + 0x44) = 1;
              return;
            }
            if ((cVar1 == '\x01') || (cVar1 == '\x02')) {
              *DAT_08003ebc = 0x18;
            }
          }
          return;
        }
      }
      else {
        if (*DAT_08003b80 != 0) {
          FUN_080081ac(0);
        }
        *(undefined1 *)(iVar4 + 0x48) = 0;
        if (*DAT_08003b84 != 0) {
          FUN_08009350();
          return;
        }
      }
    }
  }
  return;
}


