// 08004c6c FUN_08004c6c

undefined4 FUN_08004c6c(int param_1)

{
  if (*(char *)(DAT_08004c8c + 0x44) == '\x01') {
    if (param_1 == 1) {
      return 1;
    }
  }
  else if ((*(char *)(DAT_08004c8c + 0x44) == '\x02') && (param_1 == 0)) {
    return 1;
  }
  return 0;
}


