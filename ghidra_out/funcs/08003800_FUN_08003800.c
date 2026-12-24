// 08003800 FUN_08003800

void FUN_08003800(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  char local_40 [20];
  char local_2c [20];
  char local_18 [8];
  
  FUN_08002b0c(local_40,s_metalorAfoxmailDcom_08003884,0x14);
  iVar1 = FUN_08002a5c();
  uVar3 = ((uint)*(ushort *)(DAT_08003898 + 6) * iVar1) % 0x12;
  local_18[0] = local_40[uVar3];
  local_40[uVar3] = local_18[0] << 1;
  FUN_08003b06(0x3fc0,local_40,0x13);
  FUN_08003ae8(0x3fc0,local_2c,0x13);
  iVar1 = DAT_0800389c;
  uVar2 = 0;
  *(undefined4 *)(DAT_0800389c + 0xc) = 1;
  do {
    if (local_40[uVar2] != local_2c[uVar2]) {
      *(undefined4 *)(iVar1 + 0xc) = 0;
      break;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x13);
  FUN_08003b06(uVar3 + 0x3fc0,local_18,1);
  FUN_0800aa18(3,*(undefined1 *)(iVar1 + 0xc),0);
  return;
}


