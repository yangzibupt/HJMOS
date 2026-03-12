#include"string.h"

//memset 会将str所在地址的内存，用n个(char)c填满
void* memset(void* str, int c, uint32 n){
    char* cstr = (char*) str;
    for(uint32 i = 0; i < n ; i++ )
        cstr[i]=c;
    return str;
}