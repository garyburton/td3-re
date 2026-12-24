// 080061f0 FUN_080061f0

void FUN_080061f0(uint param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int *piVar2;
  char *pcVar3;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  byte bVar8;
  byte bVar9;
  undefined1 uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 uStack_28;
  
  iVar13 = DAT_080064fc;
  pcVar4 = DAT_080064f8;
  pcVar3 = DAT_080064f4;
  piVar2 = DAT_080064f0;
  uVar11 = param_1 & 0xf;
  if (*(int *)(DAT_080064e8 + 8) != 0 || *DAT_080064ec != 0) {
    return;
  }
  cVar1 = *DAT_080064f8;
  local_30._1_1_ = (byte)(param_1 >> 8);
  if (uVar11 < 0xf) {
    if ((*DAT_080064f0 == 0) && (*DAT_080064f4 != '\x02')) {
      if (uVar11 < 8) goto LAB_0800628e;
      if (uVar11 != 10) goto LAB_0800623c;
      if ((~local_30._1_1_ & 0xf) != 0) goto LAB_0800628e;
    }
    else {
      if (uVar11 != 0xb) {
        return;
      }
LAB_0800623c:
      if (cVar1 == '\x04') {
        if (((local_30._1_1_ & 0xf) != *(uint *)(DAT_080064f8 + 0xc)) &&
           (((param_1 & 0xf00) != 0 || ((uVar11 != 0xb && (uVar11 != 0xe)))))) goto LAB_080062ac;
      }
      else if ((*(uint *)(DAT_080064fc + 0x1c) != 0x10) &&
              ((*(int *)(DAT_080064fc + 8) == 0 &&
               ((local_30._1_1_ & 0xf) != *(uint *)(DAT_080064fc + 0x1c))))) {
LAB_080062ac:
        *(undefined4 *)(DAT_080064fc + 4) = 0;
        return;
      }
    }
    *(undefined4 *)(DAT_080064fc + 4) = 1;
  }
LAB_0800628e:
  local_30._2_1_ = (byte)(param_1 >> 0x10);
  bVar8 = local_30._2_1_;
  local_30._3_1_ = (byte)(param_1 >> 0x18);
  bVar9 = local_30._3_1_;
  local_2c._0_1_ = (undefined1)param_2;
  local_38 = param_1;
  local_30 = param_1;
  local_2c = param_2;
  uStack_28 = param_3;
  switch(uVar11) {
  case 4:
    uVar11 = 3;
    goto LAB_08006376;
  case 5:
  case 6:
  case 7:
    uVar11 = uVar11 - 4 & 0xff;
LAB_08006376:
    FUN_080085b4((int)&local_30 + 1,uVar11);
    break;
  case 8:
    if (*(int *)(DAT_080064f8 + 0x1c) == 0) {
      if (cVar1 != '\x04') {
LAB_080062fe:
        FUN_08006530(bVar8,bVar9);
        return;
      }
      FUN_080041a8();
      uVar10 = 0;
      if (*DAT_08006500 == '\0') goto LAB_080062f8;
LAB_080062f6:
      uVar10 = 1;
LAB_080062f8:
      FUN_080074f0(uVar10);
      return;
    }
    goto LAB_080062b6;
  case 9:
    if (*(int *)(DAT_080064f8 + 0x1c) == 0) {
      if (cVar1 != '\x04') {
        if (local_30._3_1_ != 0) {
          FUN_08006570(bVar8,bVar9);
          return;
        }
        goto LAB_080062fe;
      }
      FUN_08006594(bVar8,bVar9);
      goto LAB_080062f6;
    }
    if (local_30._3_1_ != 0) {
      local_34 = CONCAT31(local_34._1_3_,(undefined1)local_2c);
      FUN_080073b8(param_1,local_34);
      return;
    }
LAB_080062b6:
    local_34 = CONCAT31(local_34._1_3_,(undefined1)local_2c);
    FUN_080072a0(param_1,local_34);
    break;
  case 0xb:
    if (0x41 < local_30._2_1_) {
      if (local_30._2_1_ == 0x7b) {
        FUN_08002ec4();
      }
      else if (local_30._2_1_ < 0x7c) {
        if (local_30._2_1_ == 0x4a) {
          FUN_08003f74(bVar9);
        }
        else if (local_30._2_1_ == 0x78) {
          FUN_080041a8();
          *DAT_08006504 = 0;
          FUN_08007130(0xb0,0x78,0);
          if (*(int *)(pcVar4 + 0x1c) != 0) {
            FUN_08003098();
          }
        }
      }
      else if (local_30._2_1_ == 0x7c) {
        FUN_08002ec4();
        *(undefined4 *)(iVar13 + 8) = 0;
      }
      else if (local_30._2_1_ == 0x7d) {
        FUN_08002ec4();
        *(undefined4 *)(iVar13 + 8) = 1;
      }
    }
    break;
  case 0xe:
    *DAT_08006508 = local_30._2_1_ & 0x7f | (local_30._3_1_ & 0x7f) << 7;
    FUN_080070ac();
    if (*(int *)(pcVar4 + 0x1c) != 0) {
      local_38._3_1_ = (undefined1)((uint)DAT_0800650c >> 0x18);
      local_38._0_3_ = CONCAT12(local_30._3_1_,CONCAT11(local_30._2_1_,(char)DAT_0800650c));
      FUN_08009dd4(&local_38,3);
    }
    break;
  case 0xf:
    iVar12 = FUN_08004c6c(param_3);
    piVar7 = DAT_08006524;
    iVar6 = DAT_08006514;
    piVar5 = DAT_08006510;
    if (iVar12 != 0) {
      if (local_30._1_1_ == -8) {
        if (*(char *)(DAT_08006514 + 0x48) == '\x01') {
          FUN_08008528();
          *(undefined4 *)(iVar13 + 0xc) = 0;
          *(undefined4 *)(iVar6 + 0xc) = 0;
          *(undefined1 *)(iVar6 + 0x48) = 2;
        }
        else {
          uVar11 = *(int *)(iVar13 + 0xc) + 1;
          *(uint *)(iVar13 + 0xc) = uVar11;
          if (*(uint *)(iVar6 + 0x1c) <= uVar11) {
            if (*piVar5 == 0) {
              FUN_08007fe4();
            }
            else {
              FUN_08009180();
            }
            FUN_08007d40();
            *(undefined4 *)(iVar13 + 0xc) = 0;
          }
        }
        if (*DAT_08006520 == 1) {
          FUN_08008294();
        }
        *(int *)(iVar6 + 0xc) = *(int *)(iVar6 + 0xc) + 1;
        FUN_08006198();
      }
      else if (local_30._1_1_ == -6) {
        FUN_08006788();
      }
      else if (local_30._1_1_ == -5) {
        if (*pcVar3 == '\0') {
          *(undefined1 *)(DAT_08006514 + 0x48) = 2;
          *piVar2 = 1;
          iVar13 = *piVar7;
          if (iVar13 == 0) {
            iVar13 = *DAT_0800652c;
            *DAT_08006528 = iVar13;
            *piVar7 = iVar13;
          }
          else {
            *DAT_08006528 = iVar13;
          }
          FUN_08003e40();
        }
      }
      else if (local_30._1_1_ == -4) {
        if (*DAT_08006518 != 0) {
          FUN_08007d90(*DAT_0800651c);
        }
        FUN_080081ac(1);
        if (*piVar5 != 0) {
          FUN_08009350();
        }
        *(undefined1 *)(iVar6 + 0x48) = 0;
      }
    }
  }
  return;
}


