.global exec
.global exit
.global print
.global fork
.global wait

exec:
    li a7, 1
    ecall
    ret

exit:
    li a7, 2
    ecall
    ret

print:
    li a7, 3
    ecall
    ret

fork:
    li a7, 4
    ecall
    ret

wait:
    li a7, 5
    ecall
    ret