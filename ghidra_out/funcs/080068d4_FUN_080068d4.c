// 080068d4 FUN_080068d4

byte FUN_080068d4(uint param_1)

{
  char cVar1;
  byte bVar2;
  
  if (param_1 == 0) {
    return 0;
  }
  bVar2 = *DAT_08006904;
  if (bVar2 < 0xd) {
    if (param_1 <= (byte)(0xc - bVar2)) {
      return 0;
    }
    cVar1 = -(0xc - bVar2);
  }
  else {
    cVar1 = bVar2 - 0xc;
  }
  bVar2 = cVar1 + (char)param_1;
  if ((bVar2 < 0x49) && (0x17 < bVar2)) {
    return bVar2;
  }
  return 0;
}


