// 0800b804 FUN_0800b804

uint FUN_0800b804(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  
  local_40 = DAT_0800b98c;
  uStack_3c = DAT_0800b990;
  uStack_38 = DAT_0800b994;
  uStack_34 = DAT_0800b998;
  local_30 = DAT_0800b990;
  uStack_2c = DAT_0800b994;
  local_28 = DAT_0800b990;
  uStack_24 = DAT_0800b994;
  uVar2 = 0;
  uVar5 = 0;
  uVar3 = (*(uint *)(DAT_0800b99c + 4) & 0xf) >> 2;
  if (((uVar3 == 0) || (uVar3 == 1)) || (uVar3 != 2)) {
    uVar3 = DAT_0800b9a0;
  }
  else {
    uVar3 = (*(uint *)(DAT_0800b99c + 4) & 0x3fffff) >> 0x12;
    if (*(int *)(DAT_0800b99c + 4) << 4 < 0) {
      iVar4 = uVar3 + 0x11;
    }
    else {
      iVar4 = uVar3 + 2;
    }
    if (*(int *)(DAT_0800b99c + 0x2c) < 0) {
      iVar4 = iVar4 + 0x1f;
    }
    if (*(int *)(DAT_0800b99c + 4) << 0xf < 0) {
      uVar3 = DAT_0800b9a0;
      if (*(int *)(DAT_0800b99c + 0x2c) << 1 < 0) {
        uVar3 = DAT_0800b9a4;
      }
      uVar3 = (uVar3 / ((*(uint *)(DAT_0800b99c + 0x2c) & 0xf) + 1)) * iVar4;
    }
    else {
      uVar3 = DAT_0800b9a8 * iVar4;
    }
  }
  uVar6 = uVar3 >> *(sbyte *)((int)&local_40 + ((*(uint *)(DAT_0800b99c + 4) & 0xff) >> 4));
  uVar7 = uVar6 >> *(sbyte *)((int)&local_28 + ((*(uint *)(DAT_0800b99c + 4) & 0x3fff) >> 0xb));
  uVar1 = 0;
  switch(param_1) {
  case 0:
    uVar1 = uVar3;
    break;
  case 1:
    uVar1 = uVar6;
    break;
  case 2:
    uVar1 = uVar6 >> *(sbyte *)((int)&local_30 + ((*(uint *)(DAT_0800b99c + 4) & 0x7ff) >> 8));
    break;
  case 3:
    uVar1 = uVar7;
    break;
  case 4:
    if (*(int *)(DAT_0800b99c + 0x30) << 0x17 < 0) {
      uVar5 = (*(uint *)(DAT_0800b99c + 4) & 0xffff) >> 0xe;
      iVar4 = *(int *)(DAT_0800b99c + 0x30);
      if (uVar5 == 0) {
        if (-1 < iVar4) {
          uVar2 = uVar7 >> 1;
          goto LAB_0800b942;
        }
        uVar2 = 3;
      }
      else if (uVar5 == 1) {
        if (-1 < iVar4) {
          uVar2 = uVar7 >> 2;
          goto LAB_0800b942;
        }
        uVar2 = 5;
      }
      else {
        if (uVar5 != 2) {
          if (uVar5 == 3) {
            if (iVar4 < 0) {
              uVar2 = 9;
              goto LAB_0800b926;
            }
            uVar2 = uVar7 >> 3;
          }
          goto LAB_0800b942;
        }
        if (iVar4 < 0) {
          uVar2 = 7;
        }
        else {
          uVar2 = 6;
        }
      }
LAB_0800b926:
      uVar2 = uVar7 / uVar2;
    }
    else if (*(int *)(DAT_0800b99c + 0x30) << 0xf < 0) {
      uVar2 = DAT_0800b9b0;
    }
    else {
      uVar2 = DAT_0800b9ac;
    }
LAB_0800b942:
    uVar1 = uVar2;
    break;
  case 5:
    if (*(int *)(DAT_0800b99c + 0x30) << 0x19 < 0) {
      uVar1 = 0x8000;
    }
    else {
      uVar1 = 0x8012;
    }
    break;
  case 6:
    if ((*(uint *)(DAT_0800b99c + 0x30) & 3) == 0) {
      uVar5 = uVar7;
    }
    else if ((*(uint *)(DAT_0800b99c + 0x30) & 3) == 1) {
      uVar5 = uVar3;
    }
    else if ((*(uint *)(DAT_0800b99c + 0x30) & 3) == 2) {
      uVar5 = 0x8000;
    }
    else if ((~*(uint *)(DAT_0800b99c + 0x30) & 3) == 0) {
      uVar5 = DAT_0800b9a0;
    }
    uVar1 = uVar5;
  }
  return uVar1;
}


