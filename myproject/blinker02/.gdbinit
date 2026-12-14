target remote localhost:3333

# Load and run the SRAM image.  From this directory:
#   arm-none-eabi-gdb blinker02.gcc.thumb.sram.elf
#   (gdb) ram
#
# _start sets SP itself (0x20001000) and then calls notmain, so only PC
# needs to be set to the Thumb entry point at 0x01000000.
define ram
  monitor halt
  load
  monitor reg pc 0x01000001
  monitor resume
end
