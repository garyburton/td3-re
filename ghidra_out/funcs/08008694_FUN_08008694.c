// 08008694 FUN_08008694

void FUN_08008694(void)

{
  byte bVar1;
  char cVar2;
  byte *pbVar3;
  int iVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  
  pcVar5 = DAT_080086f0;
  iVar4 = DAT_080086ec;
  uVar7 = *(uint *)(DAT_080086ec + 4);
  cVar2 = *DAT_080086e8;
  if (cVar2 == '\0') {
    *(uint *)(DAT_080086ec + 4) = uVar7 & 0xffffff6f | 8;
    if (*pcVar5 == '\0') {
      uVar7 = uVar7 & 0xffffff4f | 0x48;
    }
    else {
      uVar7 = uVar7 & 0xffffff2f | 0x28;
    }
LAB_080086cc:
    *(uint *)(iVar4 + 4) = uVar7;
    return;
  }
  if (cVar2 != '\x01') {
    if (cVar2 != '\x02') {
      return;
    }
    uVar7 = uVar7 & 0xffffffe7 | 0x80;
    goto LAB_080086cc;
  }
  *(uint *)(DAT_080086ec + 4) = uVar7 & 0xffffff77 | 0x10;
  pbVar3 = DAT_08006dd8;
  bVar1 = *DAT_08006dd8;
  uVar7 = *(uint *)(DAT_08006dd8 + 4);
  uVar6 = uVar7 & 0xfffffeff;
  switch(*DAT_08006dd4) {
  case 0:
    *(uint *)(DAT_08006dd8 + 4) = uVar6;
    if (bVar1 == 0) {
      uVar7 = uVar7 & 0xfffffcff;
      goto LAB_08006dce;
    }
    if (bVar1 == 0x18) {
      uVar7 = uVar6 | 0x200;
      goto LAB_08006dce;
    }
LAB_08006dbe:
    if (0x30 < bVar1) {
      *pbVar3 = 0;
      return;
    }
    goto LAB_08006d92;
  case 1:
    uVar7 = uVar6 | 0x200;
    break;
  case 2:
    uVar7 = uVar7 & 0xfffffcff;
    break;
  case 3:
    uVar7 = uVar7 & 0xfffffdff | 0x100;
    break;
  case 4:
    *(uint *)(DAT_08006dd8 + 4) = uVar7 & 0xfffffdff;
    if (bVar1 == 0) {
      uVar7 = uVar7 & 0xfffffcff;
    }
    else {
      if (bVar1 != 0x18) goto LAB_08006dbe;
      uVar7 = uVar7 & 0xfffffdff | 0x100;
    }
LAB_08006dce:
    *(uint *)(pbVar3 + 4) = uVar7;
LAB_08006d92:
    *pbVar3 = bVar1 + 1;
switchD_08006d72_default:
    return;
  default:
    goto switchD_08006d72_default;
  }
  *(uint *)(DAT_08006dd8 + 4) = uVar7;
  return;
}


