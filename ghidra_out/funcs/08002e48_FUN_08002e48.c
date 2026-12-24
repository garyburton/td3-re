// 08002e48 FUN_08002e48

void FUN_08002e48(void)

{
  uint uVar1;
  uint local_10;
  
  uVar1 = 0;
  local_10 = DAT_08002e6c;
  do {
    local_10 = CONCAT31(local_10._1_3_,(char)uVar1) | 0xb0;
    FUN_08009dd4(&local_10,3);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x10);
  return;
}


