  .syntax unified
  .thumb
  .section .vectors, "a", %progbits
  .align 2
  .global g_vectors
g_vectors:
  .word 0x20001A20              /* initial MSP */
  .word Reset_Handler + 1       /* reset */
  .word Default_Handler + 1     /* NMI */
  .word Default_Handler + 1     /* HardFault */
  .word 0, 0, 0, 0, 0, 0, 0
  .word Default_Handler + 1     /* SVCall */
  .word Default_Handler + 1     /* DebugMon */
  .word 0
  .word Default_Handler + 1     /* PendSV */
  .word Default_Handler + 1     /* SysTick */

  .section .text.Default_Handler, "ax", %progbits
  .thumb_func
  .global Default_Handler
Default_Handler:
  b Default_Handler

  .section .text.Reset_Handler, "ax", %progbits
  .thumb_func
  .global Reset_Handler
Reset_Handler:
  bl Reset_C
1: b 1b
