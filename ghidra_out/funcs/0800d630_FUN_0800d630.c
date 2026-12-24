// 0800d630 FUN_0800d630

/* WARNING: Control flow encountered bad instruction data */

uint FUN_0800d630(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  
  if (-1 < (int)(param_1 ^ param_2)) {
    if (param_1 < param_2 || param_1 - param_2 == 0) {
      uVar3 = param_1 - param_2 ^ 0x80000000;
      param_1 = param_1 - uVar3;
      param_2 = param_2 + uVar3;
    }
    uVar3 = param_1 >> 0x17;
    uVar4 = uVar3 - (param_2 >> 0x17);
    if ((param_2 & 0x7f800000) == 0 || (uVar3 & 0xff) == 0xff) {
      if ((uVar3 & 0xff) == 0xff) {
        FUN_0800d536();
        do {
          software_interrupt(0x40);
        } while( true );
      }
      if ((param_1 & 0x7f800000) == 0) {
        param_1 = 0;
      }
      return param_1;
    }
    uVar2 = param_2 << 8 | 0x80000000;
    uVar7 = (param_1 << 8 | 0x80000000) - (uVar2 >> (uVar4 & 0xff));
    if ((int)uVar7 < 0) {
      bVar8 = (uVar7 >> 7 & 1) != 0;
      uVar3 = (uVar7 >> 8) + (uVar3 - 1) * 0x800000 + (uint)bVar8;
      if (!bVar8) {
        return uVar3;
      }
      if ((uVar7 & 0x7f) != 0) {
        return uVar3;
      }
LAB_0800d6b2:
      if (uVar2 << (0x20 - uVar4 & 0xff) == 0) {
        uVar3 = uVar3 & 0xfffffffe;
      }
      else {
        uVar3 = uVar3 - 1;
      }
      return uVar3;
    }
    if ((uVar3 & 0xfe) == 0) {
      if (uVar7 >> 7 == 0) {
        return 0;
      }
    }
    else {
      iVar1 = uVar7 * 2;
      if (iVar1 < 0) {
        bVar8 = (iVar1 >> 7 & 1U) != 0;
        uVar3 = (iVar1 >> 8) + uVar3 * 0x800000 + (uint)bVar8;
        if (!bVar8) {
          return uVar3;
        }
        if ((uVar7 & 0x3f) != 0) {
          return uVar3;
        }
        goto LAB_0800d6b2;
      }
      uVar4 = (uVar7 & 0x7fffffff) >> 1;
      if (uVar4 == 0) {
        return 0;
      }
      uVar3 = uVar3 - LZCOUNT(uVar4);
      uVar2 = 0x28U - LZCOUNT(uVar4) & 0x1f;
      if (param_1 >> 0x1f == uVar3 >> 8) {
        return (uVar4 >> uVar2 | uVar4 << 0x20 - uVar2) + uVar3 * 0x800000;
      }
    }
    return param_1 & 0x80000000;
  }
  param_2 = param_2 ^ 0x80000000;
  iVar1 = param_1 - param_2;
  if (param_1 < param_2) {
    param_1 = param_1 - iVar1;
    param_2 = param_2 + iVar1;
  }
  uVar3 = param_1 >> 0x17;
  uVar4 = uVar3 - (param_2 >> 0x17);
  if ((param_2 & 0x7f800000) == 0 || (uVar3 & 0xff) == 0xff) {
    if ((uVar3 & 0xff) == 0xff) {
      FUN_0800d536();
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if ((param_1 & 0x7f800000) == 0) {
      param_1 = param_1 & 0x80000000;
    }
    return param_1;
  }
  uVar2 = param_1 << 8 | 0x80000000;
  uVar7 = param_2 << 8 | 0x80000000;
  uVar5 = uVar7 >> (uVar4 & 0xff);
  uVar6 = uVar2 + uVar5;
  if (CARRY4(uVar2,uVar5)) {
    bVar8 = (uVar6 >> 1 & 0x80) != 0;
    uVar2 = (uVar6 >> 1 | 0x80000000) >> 8;
    uVar3 = uVar2 + uVar3 * 0x800000 + (uint)bVar8;
    if (bVar8) {
      uVar2 = uVar6 & 0xff;
    }
    uVar5 = uVar3 * 2;
    if (uVar2 != 0) {
      if (uVar5 < 0xff000000) {
        return uVar3;
      }
      goto LAB_0800d29c;
    }
  }
  else {
    bVar8 = (uVar6 >> 7 & 1) != 0;
    uVar3 = (uVar6 >> 8) + (uVar3 - 1) * 0x800000 + (uint)bVar8;
    if (!bVar8) {
      return uVar3;
    }
    uVar5 = uVar3 * 2;
    if ((uVar6 & 0x7f) != 0) {
      bVar8 = 0xfeffffff < uVar5;
    }
    if (!bVar8) {
      return uVar3;
    }
  }
  if (uVar7 << (0x20 - uVar4 & 0xff) == 0) {
    uVar3 = uVar3 & 0xfffffffe;
  }
  if (uVar5 < 0xff000000) {
    return uVar3;
  }
LAB_0800d29c:
  return (uVar3 + 0xa0000000 >> 0x17 | 0xff) << 0x17;
}


