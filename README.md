# MSP-EXP432P401R

Bare-metal MSP432P401R LaunchPad examples.

## Build

Each example builds with the system `arm-none-eabi` toolchain:

```sh
cd blinker01
make            # gcc SRAM image (default)
```

The optional `clang` target needs a legacy LLVM 3.5 toolchain
(`llc-mp-3.5`, `opt`) and is not part of `make all`.

## Debugging / running

The on-board XDS110 is driven by OpenOCD's native `xds110` driver.
`msp.cfg` sources the upstream `board/ti/msp432-launchpad.cfg` and caps
the adapter at 2.5 MHz (the limit of this early XDS110-ET):

```sh
openocd -f msp.cfg
```

Then, from an example directory:

```sh
arm-none-eabi-gdb blinker01.gcc.thumb.sram.elf
(gdb) ram
```

`ram` loads the SRAM image, sets PC to `_start`, and resumes.  When
running gdb from the top directory, load the helper script with
`(gdb) source gdbinit` before `ram`.

Requires OpenOCD >= 0.11 (tested with 0.12).
