#ifndef UART_H
#define UART_H

#include"types.h"
#include"spinlock.h"

#define UART0 0x10000000L //QEMU virt中负责字符串输出的uart基地址

#define UART_REG(reg) ((volatile int8 *)(UART0 + reg)) //计算寄存器地址，结果：指向 UART 寄存器地址的 volatile 指针

#define RHR 0	// 接收保持寄存器（读模式）
#define THR 0	// 发送保持寄存器（写模式）
#define DLL 0	// 波特率分频锁存器低字节（写模式）
#define IER 1	// 中断使能寄存器（写模式）
#define DLM 1	// 波特率分频锁存器高字节（写模式）
#define FCR 2	// FIFO 控制寄存器（写模式）
#define ISR 2	// 中断状态寄存器（读模式）
#define LCR 3	// 线路控制寄存器
#define MCR 4	// 调制解调器控制寄存器
#define LSR 5	// 线路状态寄存器
#define MSR 6	// 调制解调器状态寄存器
#define SPR 7	// 暂存寄存器（ScratchPad）

#define LSR_RX_READY (1 << 0) //数据就绪（有数据可读）
#define LSR_TX_IDLE  (1 << 5) //发送保持寄存器空（可发送）

#define uart_read_reg(reg) (*(UART_REG(reg))) //读取寄存器
#define uart_write_reg(reg, v) (*(UART_REG(reg)) = (v)) //写入寄存器

void init_uart();

void sys_uart_putc(int8 c);//系统级uart输出字符
void sys_uart_puts(int8* s);//系统级uart输出字符串
void uart_puts(int8* s);//uart输出字符串
#endif