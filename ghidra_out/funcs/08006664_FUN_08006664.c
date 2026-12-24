// 08006664 FUN_08006664

void FUN_08006664(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined1 local_10;
  undefined3 uStack_f;
  
  _local_10 = CONCAT31((int3)((uint)param_4 >> 8),0xf8);
  iVar1 = FUN_08009a58();
  if (iVar1 != 0) {
    FUN_08009918(param_1 & 0xff);
  }
  for (uVar2 = 0; uVar2 < param_1; uVar2 = uVar2 + 1) {
    FUN_08009dd4(&local_10,1);
  }
  return;
}


