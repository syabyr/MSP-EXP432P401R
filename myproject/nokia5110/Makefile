# Nokia 5110 LCD demo for MSP-EXP432P401R
#
#   make          build ELF + BIN into build/
#   make flash    program + verify via OpenOCD, then reset and run
#   make clean
#
# Override SDKROOT/CMSIS_INC/SDK_DEFS if using a different SDK copy, e.g.
# a full SimpleLink SDK:
#   make SDKROOT=<sdk>/source CMSIS_INC=<sdk>/source/third_party/CMSIS/Include SDK_DEFS=

ARMGNU ?= arm-none-eabi

# Directory containing ti/devices/msp432p4xx/...
# The default is the driverlib copy found on this machine (SDK 3.40).
SDKROOT ?= /Users/mybays/develop/controller/bluepad32.old/external/btstack/port/msp432p401lp-cc256x
CMSIS_INC ?= $(SDKROOT)/CMSIS
DRIVERLIB := $(SDKROOT)/ti/devices/msp432p4xx/driverlib

# SDK 3.40 calls the UART config struct eUSCI_UART_ConfigV1, while SDK 1.50
# used eUSCI_UART_Config.  Leave SDK_DEFS empty when building with SDK 1.50.
SDK_DEFS ?= -DeUSCI_UART_Config=eUSCI_UART_ConfigV1

BUILD := build

COPS = -Wall -O0 -g -std=gnu99 \
       -mcpu=cortex-m4 -march=armv7e-m -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 \
       -D__MSP432P401R__ -Dgcc $(SDK_DEFS) \
       -I. -I$(SDKROOT) -I$(SDKROOT)/ti/devices/msp432p4xx/inc -I$(CMSIS_INC) \
       -ffunction-sections -fdata-sections -MMD -MP

LDFLAGS = -mcpu=cortex-m4 -march=armv7e-m -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 \
          -T msp432p401r.lds -Wl,--gc-sections -Wl,-Map,$(BUILD)/nokia5110.map -static
LIBS = -Wl,--start-group -lgcc "$(DRIVERLIB)/gcc/msp432p4xx_driverlib.a" \
       -lnosys -lc -lm -Wl,--end-group

SRCS := main.c nokia5110.c printfOverride.c startup_msp432p401r_gcc.c system_msp432p401r.c
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

all: $(BUILD)/nokia5110.bin

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: %.c | $(BUILD)
	$(ARMGNU)-gcc $(COPS) -c $< -o $@

$(BUILD)/nokia5110.elf: $(OBJS) msp432p401r.lds | $(BUILD)
	$(ARMGNU)-gcc $(LDFLAGS) -o $@ $(OBJS) $(LIBS)
	$(ARMGNU)-objdump -d $@ > $(BUILD)/nokia5110.list

$(BUILD)/nokia5110.bin: $(BUILD)/nokia5110.elf
	$(ARMGNU)-objcopy -O binary $< $@

flash: all
	openocd -f ../msp.cfg \
	  -c 'init' -c 'halt' \
	  -c 'program $(BUILD)/nokia5110.elf verify' \
	  -c 'reset run' -c 'shutdown'

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean
-include $(DEPS)
