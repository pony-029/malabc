/* generated linker script pilot */
MEMORY
{
  DDR (rw) : ORIGIN = 0x00000000, LENGTH = 67108864
  TCM (rw) : ORIGIN = 0x00000000, LENGTH = 262144
}
SECTIONS {
  .stack (NOLOAD) : { *(.stack) } > TCM
  .scratch (NOLOAD) : { *(.scratch) } > TCM
}
