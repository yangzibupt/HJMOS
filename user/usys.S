.global exec
.global exit
.global fork
.global wait
.global uart
.global sleep


.global debug

exec:
    li a7, 1
    ecall
    ret

exit:
    li a7, 2
    ecall
    ret


fork:
    li a7, 3
    ecall
    ret

wait:
    li a7, 4
    ecall
    ret


uart:
    li a7, 5          
    ecall
    ret

sleep:
    li a7, 6          
    ecall
    ret    

debug:
    li a7, 30          
    ecall
    ret

