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
	$(K)/myprintf.o \
	$(K)/uart.o		\
	$(K)/string.o	\
	$(K)/kmem.o		\
	$(K)/vmem.o		\
	$(K)/uvmem.o\
	$(K)/trap.o		\
	$(K)/kernelvec.o\
	$(K)/proc.o\
	$(K)/trampoline.o\
	$(K)/swtch.o\
	$(K)/cpu.o\
	$(K)/context.o\
	$(K)/test.o

UPROGS := \
	$U/_test \

QEMU := qemu-system-riscv64

CPUS ?= 4
QEMUOPTS := -machine virt -bios none -kernel $(K)/kernel -m 128M -nographic -smp $(CPUS) -d int 2>qemu_int.log
QEMUOPTS += -drive file=fs.img,if=none,format=raw,id=x0 -device virtio-blk-device,drive=x0,bus=virtio-mmio-bus.0

QEMUOPTS_COMMON = -machine virt -bios none -kernel kernel/kernel -m 128M -nographic -smp $(CPUS)
QEMUOPTS_COMMON += -drive file=fs.img,if=none,format=raw,id=x0 -device virtio-blk-device,drive=x0,bus=virtio-mmio-bus.0
QEMUOPTS_LOG    = -d int,guest_errors -D qemu.log
QEMUOPTS_GDB    = -s -S

TOOLPREFIX := riscv64-unknown-elf-
CC := $(TOOLPREFIX)gcc
LD := $(TOOLPREFIX)ld
OBJDUMP := $(TOOLPREFIX)objdump
OBJCOPY := $(TOOLPREFIX)objcopy

# 基础编译选项（不含调试信息）
CFLAGS_BASE := -Wall -Werror -O -MD
CFLAGS_BASE += -march=rv64gc -mabi=lp64
CFLAGS_BASE += -mcmodel=medany
CFLAGS_BASE += -ffreestanding -fno-common -nostdlib -nostartfiles
CFLAGS_BASE += -fno-omit-frame-pointer -I.
CFLAGS_BASE += -DNCPU=$(CPUS)

# 默认不带调试信息
CFLAGS := $(CFLAGS_BASE)

LDFLAGS := -z max-page-size=4096

# ============================================================
# 核心思路：通过 DEBUG=1 控制是否加 -ggdb
# 普通编译：make qemu        → 精简 ELF，无调试信息
# 调试编译：make debug DEBUG=1 → 带调试信息
# ============================================================
ifdef DEBUG
  CFLAGS += -ggdb
endif

$(K)/kernel: $(KOBJS) $(K)/kernel.ld
	$(LD) $(LDFLAGS) -T $(K)/kernel.ld -o $@ $(KOBJS)
	$(OBJDUMP) -S $@ > $(K)/kernel.asm

$(K)/%.o: $(K)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(K)/%.o: $(K)/%.S
	$(CC) $(CFLAGS) -c -o $@ $<

ULIB :=

$U/%.o: $U/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$U/%.o: $U/%.S
	$(CC) $(CFLAGS) -c -o $@ $<

$U/_%: $U/%.o $(ULIB)
	$(LD) $(LDFLAGS) -N -e main -Ttext 0 -o $@ $^
	$(OBJDUMP) -S $@ > $@.asm

mkfs/mkfs: mkfs/mkfs.c $(K)/fs.h $(K)/types.h
	gcc -Werror -Wall -I. -o $@ $<

fs.img: mkfs/mkfs $(UPROGS)
	mkfs/mkfs $@ $(UPROGS)

.PHONY: all qemu clean run debug

all: qemu

qemu: $(K)/kernel fs.img
	$(QEMU) $(QEMUOPTS)

run: $(K)/kernel fs.img
	$(QEMU) $(QEMUOPTS_COMMON) $(QEMUOPTS_LOG)

debug: $(K)/kernel fs.img
	$(QEMU) $(QEMUOPTS_COMMON) $(QEMUOPTS_LOG) $(QEMUOPTS_GDB)

clean:
	rm -f $(K)/*.o $(K)/*.d $(K)/kernel $(K)/kernel.asm *.log
	rm -f $(U)/*.o $(U)/*.d $(U)/_* $(U)/*.asm
	rm -f mkfs/mkfs fs.img