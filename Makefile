.DEFAULT_GOAL := qemu

K := kernel
U := user

-include $(K)/*.d
-include $(U)/*.d

KOBJS := \
	$(K)/entry.o \
	$(K)/timer.o \
	$(K)/start.o \
	$(K)/main.o  \
	$(K)/spinlock.o \
	$(K)/sleeplock.o \
	$(K)/myprintf.o \
	$(K)/uart.o \
	$(K)/string.o \
	$(K)/kmem.o \
	$(K)/vmem.o \
	$(K)/trap.o \
	$(K)/kernelvec.o \
	$(K)/proc.o \
	$(K)/scheduler.o \
	$(K)/trampoline.o \
	$(K)/swtch.o \
	$(K)/cpu.o \
	$(K)/context.o \
	$(K)/plic.o \
	$(K)/virtio.o \
	$(K)/sysproc.o \
	$(K)/syscall.o \
	$(K)/bcache.o \
	$(K)/flash.o \
	$(K)/exe.o \
	$(K)/uservmem.o \


UPROGS := \
	$U/_main\
	$U/_shell\
	$U/_test\
	$U/_calc\
	$U/_sleep\
	$U/_clock\
	$U/_chat\




QEMU := qemu-system-riscv64

CPUS ?= 4

QEMUOPTS = -machine virt -bios none -kernel $K/kernel \
	-m 128M -smp $(CPUS) -nographic \
	-drive file=fs.img,if=none,format=raw,id=x0 \
	-device virtio-blk-device,drive=x0,bus=virtio-mmio-bus.0 \
	-drive if=pflash,file=flash.img,format=raw,unit=1

QEMUOPTS_COMMON = -machine virt -bios none -kernel kernel/kernel -m 128M -nographic -smp $(CPUS)
QEMUOPTS_COMMON += -drive file=fs.img,if=none,format=raw,id=x0 -device virtio-blk-device,drive=x0,bus=virtio-mmio-bus.0
QEMUOPTS_LOG    = -d int,guest_errors -D qemu.log
QEMUOPTS_GDB    = -s -S

TOOLPREFIX := riscv64-unknown-elf-
CC := $(TOOLPREFIX)gcc
LD := $(TOOLPREFIX)ld
OBJDUMP := $(TOOLPREFIX)objdump
OBJCOPY := $(TOOLPREFIX)objcopy

CFLAGS_BASE := -Wall -Werror -O -MD
CFLAGS_BASE += -march=rv64gc -mabi=lp64
CFLAGS_BASE += -mcmodel=medany
CFLAGS_BASE += -ffreestanding -fno-common -nostdlib -nostartfiles
CFLAGS_BASE += -fno-omit-frame-pointer -I.
CFLAGS_BASE += -DNCPU=$(CPUS)

CFLAGS := $(CFLAGS_BASE)

LDFLAGS := -z max-page-size=4096

ifdef DEBUG
  CFLAGS += -ggdb
endif


MKFLASH = tools/mkflash
FLASH_ARGS := $(foreach prog,$(UPROGS),$(patsubst $U/_%,%,$(prog)) $(prog))
$(MKFLASH): tools/mkflash.c
	gcc -o $(MKFLASH) tools/mkflash.c

$(K)/kernel: $(KOBJS) $(K)/kernel.ld
	$(LD) $(LDFLAGS) -T $(K)/kernel.ld -o $@ $(KOBJS)
	$(OBJDUMP) -S $@ > $(K)/kernel.asm

$(K)/%.o: $(K)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(K)/%.o: $(K)/%.S
	$(CC) $(CFLAGS) -c -o $@ $<


ULIB := $U/usys.o

$U/%.o: $U/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$U/%.o: $U/%.S
	$(CC) $(CFLAGS) -c -o $@ $<

$U/_%: $U/%.o $(ULIB)
	$(LD) $(LDFLAGS) -N -e main -Ttext 0 -o $@ $^
	$(OBJDUMP) -S $@ > $@.asm

# ========== 目标 ==========
.PHONY: all qemu clean run debug

all: qemu

qemu: $(K)/kernel fs.img flash.img
	$(QEMU) $(QEMUOPTS)

run: $(K)/kernel fs.img flash.img
	$(QEMU) $(QEMUOPTS_COMMON) $(QEMUOPTS_LOG)

debug: $(K)/kernel fs.img flash.img
	$(QEMU) $(QEMUOPTS_COMMON) $(QEMUOPTS_LOG) $(QEMUOPTS_GDB)

flash.img: $(MKFLASH) $(UPROGS)
	$(MKFLASH) flash.img $(FLASH_ARGS)

fs.img:
	dd if=/dev/zero of=fs.img bs=1M count=10

clean:
	rm -f $(K)/*.o $(K)/*.d $(K)/kernel $(K)/kernel.asm *.log
	rm -f $(U)/*.o $(U)/*.d $(U)/_* $(U)/*.asm
	rm -f fs.img flash.img $(MKFLASH)