// 08003b88 FUN_08003b88

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08003b88(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  pcVar2 = DAT_08003c8c;
  if (*(int *)(DAT_08003c8c + 4) == 0) {
    iVar5 = DAT_08003c94;
  }
  else {
    iVar5 = DAT_08003c90;
  }
  uVar4 = 0;
  do {
    cVar1 = *pcVar2;
    if (cVar1 == '\0') {
      iVar3 = FUN_08002a5c();
      switch((uint)(_DAT_e000e018 * iVar3) % 0x14) {
      case 5:
      case 6:
      case 7:
      case 8:
        goto switchD_08003bd4_caseD_5;
      case 9:
      case 10:
switchD_08003bd4_caseD_9:
        *(undefined1 *)(iVar5 + uVar4 + 0x11) = 1;
        break;
      case 0xb:
      case 0xc:
      case 0xd:
      case 0xe:
switchD_08003bd4_caseD_b:
        *(undefined1 *)(iVar5 + uVar4 + 0x11) = 0;
        break;
      default:
switchD_08003c76_default:
        *(undefined1 *)(iVar5 + uVar4 + 0x11) = 0;
        goto LAB_08003c04;
      }
      *(undefined1 *)(iVar5 + uVar4 + 0x21) = 1;
    }
    else if (cVar1 == '\x01') {
      iVar3 = FUN_08002a5c();
      switch((uint)(_DAT_e000e018 * iVar3) % 0x14) {
      case 7:
        break;
      case 8:
        goto switchD_08003bd4_caseD_9;
      case 9:
      case 10:
      case 0xb:
      case 0xc:
        goto switchD_08003bd4_caseD_b;
      default:
        goto switchD_08003c76_default;
      }
switchD_08003bd4_caseD_5:
      *(undefined1 *)(iVar5 + uVar4 + 0x11) = 1;
LAB_08003c04:
      *(undefined1 *)(iVar5 + uVar4 + 0x21) = 0;
    }
    else {
      if (cVar1 == '\x02') {
        iVar3 = FUN_08002a5c();
        switch((uint)(_DAT_e000e018 * iVar3) % 0x14) {
        case 6:
        case 7:
        case 8:
          break;
        case 9:
          goto switchD_08003bd4_caseD_9;
        case 10:
        case 0xb:
        case 0xc:
          goto switchD_08003bd4_caseD_b;
        default:
          goto switchD_08003c76_default;
        }
        goto switchD_08003bd4_caseD_5;
      }
      if (cVar1 == '\x03') {
        iVar3 = FUN_08002a5c();
        switch((uint)(_DAT_e000e018 * iVar3) % 0x19) {
        case 5:
        case 6:
        case 7:
          break;
        case 8:
        case 9:
          goto switchD_08003bd4_caseD_9;
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
          goto switchD_08003bd4_caseD_b;
        default:
          goto switchD_08003c76_default;
        }
        goto switchD_08003bd4_caseD_5;
      }
    }
    uVar4 = uVar4 + 1;
    if (0xf < uVar4) {
      return;
    }
  } while( true );
}


