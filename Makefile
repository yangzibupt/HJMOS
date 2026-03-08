.DEFAULT_GOAL := qemu

K := kernel
U := user

-include $(K)/*.d

# 新增kernel/printf.o到编译列表
OBJS := \
	$(K)/entry.o \
	$(K)/start.o \
	$(K)/main.o \
	$(K)/printf.o  # 新增printf.o

QEMU := qemu-system-riscv64

TOOLPREFIX := riscv64-unknown-elf-
CC := $(TOOLPREFIX)gcc
LD := $(TOOLPREFIX)ld
OBJDUMP := $(TOOLPREFIX)objdump

# 新增 -fno-builtin 屏蔽标准库内置函数（解决putc/puts/printf重名警告）
CFLAGS := -Wall -Werror -O -ggdb -MD -fno-builtin
CFLAGS += -march=rv64gc -mabi=lp64
CFLAGS += -mcmodel=medany
CFLAGS += -ffreestanding -fno-common -nostdlib -nostartfiles
CFLAGS += -fno-omit-frame-pointer -I.

LDFLAGS := -z max-page-size=4096

$(K)/kernel: $(OBJS) $(K)/kernel.ld
	$(LD) $(LDFLAGS) -T $(K)/kernel.ld -o $@ $(OBJS)
	$(OBJDUMP) -S $@ > $(K)/kernel.asm

$(K)/%.o: $(K)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(K)/%.o: $(K)/%.S
	$(CC) $(CFLAGS) -c -o $@ $<

QEMUOPTS := -machine virt -bios none -kernel $(K)/kernel -m 128M -nographic -smp 1

.PHONY: all qemu clean
all: qemu

qemu: $(K)/kernel
	$(QEMU) $(QEMUOPTS)

clean:
	rm -f $(K)/*.o $(K)/*.d $(K)/kernel $(K)/kernel.asm