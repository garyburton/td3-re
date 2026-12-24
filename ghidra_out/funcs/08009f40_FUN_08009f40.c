// 08009f40 FUN_08009f40

void FUN_08009f40(void)

{
  undefined4 uVar1;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined1 local_30;
  undefined1 local_2f;
  char local_2e;
  undefined1 local_2d;
  undefined1 local_2c;
  undefined3 uStack_2b;
  undefined1 auStack_28 [36];
  
  local_38 = DAT_08009f90;
  uStack_34 = DAT_08009f94;
  _local_30 = CONCAT11(*(undefined1 *)(DAT_08009fa4 + 0x18),*DAT_08009fa0);
  _local_30 = CONCAT13(*(undefined1 *)(DAT_08009fa4 + 0x10),
                       CONCAT12(*(char *)(DAT_08009fa4 + 1),_local_30));
  _local_2c = CONCAT31((int3)((uint)DAT_08009f9c >> 8),*(undefined1 *)(DAT_08009fa4 + 0x14));
  if (*(char *)(DAT_08009fa4 + 1) == '\x03') {
    _local_30 = CONCAT11(*(undefined1 *)(DAT_08009fa4 + 4),*DAT_08009fa0);
  }
  uVar1 = FUN_08006868(&local_38,auStack_28,0xe);
  FUN_080099c0(auStack_28,uVar1);
  return;
}


