// 0800d084 FUN_0800d084

void FUN_0800d084(int param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  code *pcVar3;
  
  pbVar2 = DAT_0800d0e8;
  bVar1 = *(byte *)(param_2 + 2);
  *DAT_0800d0e8 = bVar1;
  if (1 < bVar1) {
LAB_0800d09e:
    FUN_0800c68c(param_1,param_2);
    return;
  }
  if (*(char *)(param_1 + 0xd) == '\x02') {
    if (bVar1 == 0) goto LAB_0800d0d2;
    *(byte *)(param_1 + 0xc) = bVar1;
    *(undefined1 *)(param_1 + 0xd) = 3;
LAB_0800d0ca:
    pcVar3 = *(code **)(param_1 + 0x108);
  }
  else {
    if (*(char *)(param_1 + 0xd) != '\x03') goto LAB_0800d09e;
    if (bVar1 != 0) {
      if (*(byte *)(param_1 + 0xc) == bVar1) goto LAB_0800d0d2;
      (**(code **)(param_1 + 0x10c))(param_1,*(byte *)(param_1 + 0xc));
      *(byte *)(param_1 + 0xc) = *pbVar2;
      goto LAB_0800d0ca;
    }
    *(undefined1 *)(param_1 + 0xd) = 2;
    *(undefined1 *)(param_1 + 0xc) = 0;
    pcVar3 = *(code **)(param_1 + 0x10c);
  }
  (*pcVar3)(param_1);
LAB_0800d0d2:
  FUN_0800c5ca(param_1);
  return;
}


