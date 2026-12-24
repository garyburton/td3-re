// 0800aa40 FUN_0800aa40

undefined4 FUN_0800aa40(undefined1 *param_1,undefined1 *param_2,int *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = param_1 + 1;
  switch(*param_1) {
  case 2:
  case 6:
  case 0xc:
  case 0xd:
    *param_2 = *puVar1;
    param_2[1] = param_1[2];
    iVar2 = *param_3 + 2;
    break;
  case 3:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xe:
    *param_2 = *puVar1;
    param_2[1] = param_1[2];
    param_2[2] = param_1[3];
    iVar2 = *param_3 + 3;
    break;
  case 4:
    *param_2 = *puVar1;
    param_2[1] = param_1[2];
    param_2[2] = param_1[3];
    *param_3 = *param_3 + 3;
    return 0;
  case 5:
    *param_2 = *puVar1;
    iVar2 = *param_3 + 1;
    break;
  case 0xf:
    *param_2 = *puVar1;
    *param_3 = *param_3 + 1;
    if (*(char *)(DAT_0800aab8 + 0xc) == -0x10) {
      return 0;
    }
  default:
    goto switchD_0800aa4c_default;
  }
  *param_3 = iVar2;
switchD_0800aa4c_default:
  return 1;
}


