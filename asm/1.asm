.global _start
.section .text

#0x40 write
#stdout = 1 (linux)

_start:
  mov x8, #0x40
  mov x0, #1
  ldr x1, =message
  mov x2, #5
  svc #0

  mov x8, #0x5D
  mov x0, #67
  svc #0

.section .data
  message:
  .ascii "FUCK\n"
