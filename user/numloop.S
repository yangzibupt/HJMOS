.section .text
    .globl _start
_start:
    # a2 = UART base
    lui     a2, 0x10000

main_loop:
    li      s0, 0              # i = 0

num_loop:
    # 打印 i
    mv      a0, s0
    jal     ra, print_uint

    # 打印空格
    li      a3, 32             # ' '
    jal     ra, putc_uart

    # 延时约0.2秒（需要按CPU频率校准）
    jal     ra, delay_200ms

    # i++
    addi    s0, s0, 1
    li      t0, 1001
    blt     s0, t0, num_loop

    j       main_loop

putc_uart:
1:  lbu     a4, 5(a2)          # LSR
    andi    a4, a4, 0x20       # THRE
    beqz    a4, 1b
    sb      a3, 0(a2)          # THR
    ret

# -----------------------------------
# 粗略0.2秒延时（busy-loop）
# 公式：cycles ≈ outer * inner * (每轮指令周期)
# 需要实机校准 OUTER/INNER
# -----------------------------------
delay_200ms:
    li      t3, 400            # OUTER（先给一组初值）
1:
    li      t4, 60000          # INNER（先给一组初值）
2:
    addi    t4, t4, -1
    bnez    t4, 2b
    addi    t3, t3, -1
    bnez    t3, 1b
    ret

print_uint:
    addi    sp, sp, -32
    sd      ra, 24(sp)
    sd      s1, 16(sp)
    sd      s2, 8(sp)

    mv      s1, a0             # n
    li      s2, 0              # len

    beqz    s1, .Lzero

.Lconv:
    li      t0, 10
    remu    t1, s1, t0         # digit
    divu    s1, s1, t0         # n /= 10
    addi    t1, t1, 48         # '0'+digit
    add     t2, sp, s2
    sb      t1, 0(t2)          # 存到临时缓冲(逆序)
    addi    s2, s2, 1
    bnez    s1, .Lconv
    j       .Lprint

.Lzero:
    li      t1, 48
    sb      t1, 0(sp)
    li      s2, 1

.Lprint:
    addi    s2, s2, -1
    bltz    s2, .Ldone
    add     t2, sp, s2
    lbu     a3, 0(t2)
    jal     ra, putc_uart
    j       .Lprint

.Ldone:
    ld      s2, 8(sp)
    ld      s1, 16(sp)
    ld      ra, 24(sp)
    addi    sp, sp, 32
    ret

# riscv64-unknown-elf-as -march=rv64imac -mabi=lp64 -o numloop.o numloop.S
# riscv64-unknown-elf-objcopy -O binary -j .text numloop.o numloop.bin
# xxd -i numloop.bin