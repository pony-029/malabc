/* generated linker script pilot */
MEMORY
{
  DDR (rw) : ORIGIN = 0x00000000, LENGTH = 134217728
  DTCM (rw) : ORIGIN = 0x00000000, LENGTH = 262144
  ITCM (rw) : ORIGIN = 0x00000000, LENGTH = 65536
}
SECTIONS {
  .stack (NOLOAD) : { *(.stack) } > DTCM
  .scratch (NOLOAD) : { *(.scratch) } > DTCM
}
