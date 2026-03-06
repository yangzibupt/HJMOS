-include $(K)/*.d
############# Makefile定义常熟部分 #############
K=kernel                                
U=user

OBJS = \                                
  $(K)/entry.o \                        
  $(K)/start.o \                       
  $(K)/main.o       

QEMU = qemu-system-riscv64                                    # 目标平台

TOOLPREFLIX = riscv64-unkown-elf-                             # 交叉编译工具前缀
CC=$(TOOLPREFIX)gcc                                           # C 编译器
LD=$(TOOLPREFIX)ld                                            # 链接器
OBJDUMP=$(TOOLPREFIX)objdump                                  # 反汇编工具

CFLAGS = -Wall -Werror -O -ggdb -MD                           # 编译选项：
                                                              # -Wall: 打开常见警告
                                                              # -Werror: 警告当错误处理
                                                              # -O: 优化
                                                              # -ggdb: 生成 GDB 调试信息
                                                              # -MD: 生成依赖文件(.d)
CFLAGS += -march=rv64gc -mabi=lp64                            # 目标 ISA/ABI：RV64GC + lp64
CFLAGS += -mcmodel=medany                                     # 代码模型 medany（RISC-V 内核常用）
CFLAGS += -ffreestanding -fno-common -nostdlib -nostartfiles
                                                              # -ffreestanding: 独立环境（非宿主程序）
                                                              # -fno-common: 未初始化全局变量不放 common
                                                              # -nostdlib: 不链接标准库
                                                              # -nostartfiles: 不使用默认启动文件
CFLAGS += -fno-omit-frame-pointer -I.                         # 保留帧指针便于调试；头文件搜索当前目录

LDFLAGS = -z max-page-size=4096                               # 告诉链接器最大页大小为 4KB（便于页对齐控制）

############# makefile编译并链接 #############

# 规则：
# 目标 依赖
#   规则命令行1
#   规则命令行2
#   ...
# 特殊符号 ：
# $@ 当前目标
$(K)/kernel: $(OBJS) $(K)/kernel.ld                           # 生成内核镜像kernel/kernel；依赖.o 和.ld
	$(LD) $(LDFLAGS) -T $(K)/kernel.ld -o $@ $(OBJS)                                      
	$(OBJDUMP) -S $@ > $(K)/kernel.asm    


$(K)/%.o: $(K)/%.c                                            # 把 kernel/*.c 编译为 kernel/*.o
	$(CC) $(CFLAGS) -c -o $@ $<


$(K)/%.o: $(K)/%.S                                            # 把 kernel/*.S 编译为 kernel/*.o
	$(CC) $(CFLAGS) -c -o $@ $<


QEMUOPTS = -machine virt -bios none -kernel $(K)/kernel -m 128M -nographic -smp 1
                                                              # QEMU 参数：
                                                              # -machine virt: 使用通用 virt 板
                                                              # -bios none: 不加载 BIOS（直接内核）
                                                              # -kernel ...: 加载内核镜像
                                                              # -m 128M: 128MB 内存
                                                              # -nographic: 无图形，串口输出到终端
                                                              # -smp 1: 1 个 CPU 核

############# 定义makefile指令 #############
qemu: $(K)/kernel                                             # 执行make qemu时运行    
	$(QEMU) $(QEMUOPTS)

clean:                                                        # 清理构建产物
	rm -f $(K)/*.o $(K)/*.d $(K)/kernel $(K)/kernel.asm
