//内核逻辑层入口，使用printf函数测试
#include<stdint.h>
#include<stdarg.h>

extern int printf(const char *fmt, ...);

void main(void){
    int32_t a=123;

    printf("这是孔令的%d的%s的%c的%x\n",a,"printf",'c',a);
    while(1){}
}
