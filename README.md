这是主分支，提交需要通过pr。不要自己审核自己

这是北邮操作系统实践等待大作业，hjm os项目。

0. 准备阶段
选架构：建议 RISC-V + QEMU（资料新，坑少）
搭建交叉编译链、Makefile、gdb 调试
先实现“能编译、能跑空内核”
1. 启动链路（Boot）
目标：看到第一行输出。

引导程序加载内核到内存
切到合适特权级（S-mode）
建立最小栈
跳转 main
串口输出 hello kernel
里程碑：QEMU 启动后有稳定输出。

2. 基础硬件抽象
UART 驱动（打印/输入）
中断入口（trap vector）
时钟中断（timer tick）
简单 panic/log 机制
里程碑：每秒打印 tick，说明中断正常。

3. 内存管理
物理页分配器（free list）
内核页表（开启分页）
用户地址空间创建/销毁
copyin/copyout（用户<->内核数据拷贝）
里程碑：能创建一个用户进程地址空间并切换进去。

4. 进程与调度
proc 结构、进程表
fork/exit/wait/kill（可先做子集）
上下文切换（swtch）
调度器（轮转即可）
sleep/wakeup 机制
里程碑：两个用户程序轮流运行。

5. 系统调用框架
ecall 进入内核
syscall 分发表
先做最小调用：write, exit, fork, wait, getpid
里程碑：用户态 printf("hi") 可工作。

6. 文件系统（分两步）
6.1 极简版
先做 ramfs 或只读内存文件，验证 VFS/FD 框架
6.2 类 xv6 磁盘文件系统
块缓存（buffer cache）
日志（可后做）
inode/目录/路径名解析
open/read/write/close/link/unlink
mkfs 镜像工具
里程碑：shell 可 ls/cat/echo > file。

7. 设备与终端
console 驱动（行缓冲、退格）
pipe
可选：块设备更完整实现
里程碑：管道命令 ls | wc 可跑。

8. 用户态与 shell
C 运行时最小支持
init 进程
sh（命令解析、fork/exec/wait）
基本用户命令集（ls, cat, echo, mkdir...）
里程碑：进入交互 shell 可日常操作。

9. 完善与加分项
抢占式调度优化
虚拟内存高级特性（COW）
更好的错误处理
测试框架与压力测试
文档：设计说明 + 调试手册