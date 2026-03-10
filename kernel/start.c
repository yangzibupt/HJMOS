/*
用于汇编入口和内核逻辑之间的过渡层
后续添加：关中断，设置trap向量，初始化页表
*/
#include<stdint.h>

extern void main(void);

void start(void){
    
    main();
    while(1){}      
}