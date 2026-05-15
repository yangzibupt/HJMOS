#ifndef USERLIB_H
#define USERLIB_H

/* ========== 进程管理系统调用 ========== */

int exec(const char *path, char **argv);
void exit() __attribute__((noreturn));
int fork(void);
int wait(void);
void sleep(int);

/* exec: 执行新程序
 * path: 可执行文件路径
 * argv: 参数数组，argv[0]为程序名，argv[argc]必须为NULL
 * 返回值: 成功返回0，失败返回-1
 * 注意: 成功时不会返回，当前进程被替换
 */

/* exit: 终止当前进程
 * 注意: 此函数不会返回
 */

/* fork: 创建子进程
 * 返回值: 父进程中返回子进程PID，子进程中返回0，失败返回-1
 */

/* wait: 等待子进程结束
 * 返回值: 子进程的PID，失败返回-1
 */

/* sleep: 进程休眠指定秒数
 * seconds: 休眠的秒数
 */

/* ========== 设备I/O系统调用 ========== */

int uart(int cmd, long arg);
int net(int cmd, long arg1, long arg2);
int debug(int cmd, long arg);

/* uart: UART设备操作
 * cmd: 命令类型 (0=PUTC, 1=PUTS, 2=GETC, 3=GETC_BLOCKING, 4=GETS_BLOCKING)
 * arg: 命令参数
 * 返回值: 根据命令类型返回不同结果
 */

/* net: 网络设备操作
 * cmd: 命令类型 (0=INFO, 1=SEND, 2=RECV)
 * arg1, arg2: 命令参数
 * 返回值: 操作结果
 */

/* debug: 调试接口
 * cmd: 调试命令
 * arg: 调试参数
 * 返回值: 调试结果
 */

/* ========== 文件系统系统调用 ========== */

int open(const char *path, int mode);
int read(int fd, void *buf, int n);
int write(int fd, const void *buf, int n);
int close(int fd);
int fstat(int fd, void *stat);
int mkdir(const char *path);
int unlink(const char *path);
int chdir(const char *path);
int dup(int fd);
void *sbrk(int increment);

/* open: 打开文件
 * path: 文件路径
 * mode: 打开模式 (0=只读)
 * 返回值: 文件描述符(>=0)，失败返回-1
 * 注意: 文件描述符是有限资源，使用后必须close
 */

/* read: 从文件描述符读取数据
 * fd: 文件描述符
 * buf: 接收缓冲区
 * n: 要读取的字节数
 * 返回值: 实际读取的字节数，0表示EOF，-1表示错误
 */

/* write: 向文件描述符写入数据
 * fd: 文件描述符 (1=stdout, 2=stderr)
 * buf: 数据缓冲区
 * n: 要写入的字节数
 * 返回值: 实际写入的字节数，-1表示错误
 */

/* close: 关闭文件描述符
 * fd: 文件描述符
 * 返回值: 0表示成功，-1表示错误
 * 注意: 必须关闭不再使用的文件描述符以释放资源
 */

/* fstat: 获取文件状态
 * fd: 文件描述符
 * stat: 状态结构体指针
 * 返回值: 0表示成功，-1表示错误
 */

/* mkdir: 创建目录
 * path: 目录路径
 * 返回值: 0表示成功，-1表示错误
 */

/* unlink: 删除文件
 * path: 文件路径
 * 返回值: 0表示成功，-1表示错误
 */

/* chdir: 改变当前工作目录
 * path: 目标目录路径
 * 返回值: 0表示成功，-1表示错误
 */

/* dup: 复制文件描述符
 * fd: 原文件描述符
 * 返回值: 新的文件描述符，-1表示错误
 */

/* sbrk: 调整堆大小
 * increment: 增量（正数增加堆，负数减少堆）
 * 返回值: 旧的堆顶指针
 * 注意: 用于动态内存管理
 */

#endif