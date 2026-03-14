.DEFAULT_GOAL := qemu

K := kernel
U := user

-include $(K)/*.d

OBJS := \
	$(K)/entry.o \
	$(K)/start.o \
	$(K)/main.o  \
	$(K)/spinlock.o \
	$(K)/myprintf.o \
	$(K)/uart.o		\
	$(K)/string.o		\
	$(K)/kmem.o		\
	$(K)/vmem.o		\
	$(K)/test.o		

QEMU := qemu-system-riscv64

CPUS ?= 8
# QEMUOPTS := -machine virt -bios none -kernel $(K)/kernel -m 128M -nographic -smp $(CPUS)

QEMUOPTS := -machine virt -bios none -kernel kernel/kernel \
            -m 128M -nographic -smp 8 \
            -s -d int,guest_errors -D qemu.log
QEMUOPTS += -s -S
TOOLPREFIX := riscv64-unknown-elf-
CC := $(TOOLPREFIX)gcc
LD := $(TOOLPREFIX)ld
OBJDUMP := $(TOOLPREFIX)objdump

CFLAGS := -Wall -Werror -O -ggdb -MD
CFLAGS += -march=rv64gc -mabi=lp64
CFLAGS += -mcmodel=medany
CFLAGS += -ffreestanding -fno-common -nostdlib -nostartfiles
CFLAGS += -fno-omit-frame-pointer -I.
CFLAGS += -DNCPU=$(CPUS)

LDFLAGS := -z max-page-size=4096

$(K)/kernel: $(OBJS) $(K)/kernel.ld
	$(LD) $(LDFLAGS) -T $(K)/kernel.ld -o $@ $(OBJS)
	$(OBJDUMP) -S $@ > $(K)/kernel.asm

$(K)/%.o: $(K)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(K)/%.o: $(K)/%.S
	$(CC) $(CFLAGS) -c -o $@ $<



.PHONY: all qemu clean
all: qemu

qemu: $(K)/kernel
	$(QEMU) $(QEMUOPTS)

clean:
	rm -f $(K)/*.o $(K)/*.d $(K)/kernel $(K)/kernel.asm