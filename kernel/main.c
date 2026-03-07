//内核逻辑层入口，使用printf函数测试
#include<stdint.h>
#include<stdarg.h>

extern int printf(const char *fmt, ...);

void main(void){
    printf("这是孔令的printf\n");
    while(1){}
}
