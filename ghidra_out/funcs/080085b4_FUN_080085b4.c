// 080085b4 FUN_080085b4

void FUN_080085b4(byte *param_1,uint param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  undefined1 *puVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  bool bVar8;
  undefined1 auStack_a0 [127];
  undefined1 local_21;
  
  piVar4 = DAT_0800868c;
  puVar3 = DAT_08008688;
  do {
    do {
      while( true ) {
        bVar8 = param_2 == 0;
        param_2 = param_2 - 1 & 0xff;
        if (bVar8) {
          return;
        }
        pbVar7 = param_1 + 1;
        bVar2 = *param_1;
        param_1 = pbVar7;
        if (-1 < (int)((uint)bVar2 << 0x18)) break;
        if (bVar2 == 0xf0) {
          puVar3[0xa2] = puVar3[0xa2] | 1;
          *puVar3 = 0xf0;
          *(undefined4 *)(puVar3 + 0x80) = 1;
        }
        else {
          bVar1 = puVar3[0xa2];
          if (bVar2 != 0xf7) goto LAB_08008600;
          if ((bVar1 & 1) != 0) {
            puVar3[0xa2] = bVar1 & 0xfe;
            FUN_0800a148(puVar3,param_3);
            if (param_3 == 1) {
              if ((*DAT_08008690 == '\0') && (*piVar4 == 0)) {
                iVar6 = *(int *)(puVar3 + 0x80);
                *(int *)(puVar3 + 0x80) = iVar6 + 1;
                puVar3[iVar6] = 0xf7;
                FUN_08006854(puVar3,*(undefined4 *)(puVar3 + 0x80));
                uVar5 = FUN_08006868(puVar3,auStack_a0,*(undefined4 *)(puVar3 + 0x80));
                if (0x80 < uVar5) {
                  local_21 = 0xf7;
                }
                FUN_080099c0(auStack_a0,uVar5);
              }
              *piVar4 = 0;
            }
          }
        }
      }
      bVar1 = puVar3[0xa2];
    } while ((bVar1 & 1) == 0);
    uVar5 = *(uint *)(puVar3 + 0x80);
    if (uVar5 < 0x7f) {
      *(uint *)(puVar3 + 0x80) = uVar5 + 1;
      puVar3[uVar5] = bVar2;
    }
    else {
LAB_08008600:
      puVar3[0xa2] = bVar1 & 0xfe;
    }
  } while( true );
}


