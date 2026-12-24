// 0800b774 FUN_0800b774

void FUN_0800b774(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0800b7fc;
  *(uint *)(DAT_0800b7fc + 4) = *(uint *)(DAT_0800b7fc + 4) & 0xffff3fff;
  *(uint *)(iVar1 + 0x30) = *(uint *)(iVar1 + 0x30) & DAT_0800b800;
  switch(param_1) {
  case 0:
    uVar2 = *(uint *)(iVar1 + 0x30) & 0xfffeffff;
    goto LAB_0800b7a6;
  case 1:
    uVar2 = *(uint *)(iVar1 + 0x30) | 0x10000;
LAB_0800b7a6:
    *(uint *)(iVar1 + 0x30) = uVar2;
    uVar2 = *(uint *)(iVar1 + 0x30) & 0xfffffeff;
    goto LAB_0800b7d8;
  case 2:
    uVar2 = *(uint *)(iVar1 + 4);
    break;
  case 3:
    uVar2 = *(uint *)(iVar1 + 4);
    goto LAB_0800b7c8;
  case 4:
    uVar2 = *(uint *)(iVar1 + 4) | 0x4000;
    break;
  case 5:
    uVar2 = *(uint *)(iVar1 + 4) | 0x4000;
    goto LAB_0800b7c8;
  case 6:
    uVar2 = *(uint *)(iVar1 + 4) | 0x8000;
    break;
  case 7:
    uVar2 = *(uint *)(iVar1 + 4) | 0x8000;
    goto LAB_0800b7c8;
  case 8:
    uVar2 = *(uint *)(iVar1 + 4) | 0xc000;
    break;
  case 9:
    uVar2 = *(uint *)(iVar1 + 4) | 0xc000;
LAB_0800b7c8:
    *(uint *)(iVar1 + 4) = uVar2;
    *(uint *)(iVar1 + 0x30) = *(uint *)(iVar1 + 0x30) | 0x80000000;
    goto LAB_0800b7d2;
  default:
    goto switchD_0800b78a_default;
  }
  *(uint *)(iVar1 + 4) = uVar2;
LAB_0800b7d2:
  uVar2 = *(uint *)(iVar1 + 0x30) | 0x100;
LAB_0800b7d8:
  *(uint *)(iVar1 + 0x30) = uVar2;
switchD_0800b78a_default:
  return;
}


