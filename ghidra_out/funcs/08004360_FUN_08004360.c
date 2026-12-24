// 08004360 FUN_08004360

undefined4 FUN_08004360(uint param_1)

{
  uint uVar1;
  
  uVar1 = 1 << (param_1 & 0xff);
  if ((*(ushort *)(DAT_08004380 + 0x36) & uVar1) != 0) {
    return 0;
  }
  if ((*(ushort *)(DAT_08004380 + 0x34) & uVar1) == 0) {
    return 1;
  }
  return 2;
}


