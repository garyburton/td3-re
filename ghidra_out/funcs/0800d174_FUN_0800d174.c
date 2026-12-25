// 0800d174 FUN_0800d174

undefined4 FUN_0800d174(int param_1)

{
  byte bVar1;
  int iVar2;
  uint local_10;
  uint local_c;
  
  bVar1 = *(byte *)(param_1 + 0x24);
  local_10 = *(uint *)(param_1 + 0x24);
  local_c = *(uint *)(param_1 + 0x28);
  *(uint *)(param_1 + 0x20) = (uint)*(ushort *)(param_1 + 0x2a);
  if ((bVar1 & 0x60) == 0) {
    (**(code **)(DAT_0800d20c + (local_10 >> 8 & 0xff) * 4))(param_1,&local_10);
  }
  else if ((bVar1 & 0x60) == 0x20) {
    if ((*(char *)(param_1 + 0xd) == '\x03') && ((byte)local_c < 2)) {
      iVar2 = (**(code **)(param_1 + 0x110))(param_1);
      if (local_c >> 0x10 == 0 && iVar2 == 0) {
        FUN_0800c5ca(param_1);
      }
    }
    else {
      FUN_0800c68c(param_1,&local_10);
    }
  }
  else if ((bVar1 & 0x60) != 0x40) {
    FUN_0800c870(param_1,bVar1 & 0x80);
  }
  return 0;
}


