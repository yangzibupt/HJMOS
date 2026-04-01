#include"string.h"

//memset 会将str所在地址的内存，用n个(char)c填满
void* memset(void* str, int c, uint32 n){
    /*旧版代码，
    char* cstr = (char*) str;
    for(uint32 i = 0; i < n ; i++ )
        cstr[i]=c;
    */
    uint8 *p = (uint8*)str;
    uint32 len = n;

    // 先逐字节写到 8 字节对齐
    while (len && (((uint64)p) & 7ULL)) {
        *p++ = (uint8)c;
        len--;
    }

    // 组装 8 字节重复字节模式
    uint64 byte = (uint8)c;
    uint64 pattern = byte;
    pattern |= pattern << 8;
    pattern |= pattern << 16;
    pattern |= pattern << 32;

    // 按 8 字节批量写
    uint64 *p64 = (uint64*)p;
    while (len >= 8) {
        *p64++ = pattern;
        len -= 8;
    }

    // 收尾余数
    p = (uint8*)p64;
    while (len) {
        *p++ = (uint8)c;
        len--;
    }

    return str;
}

void* memmove(void *dst, const void *src, uint32 n){
  const char *s;
  char *d;

  if(n == 0)
    return dst;
  s = src;
  d = dst;
  if(s < d && s + n > d){
    s += n;
    d += n;
    while(n-- > 0)
      *--d = *--s;
  } else
    while(n-- > 0)
      *d++ = *s++;

  return dst;
}
int
strlen(const char *s)
{
  int n;

  for(n = 0; s[n]; n++)
    ;
  return n;
}
int strncmp(const char *p, const char *q, uint32 n){
  while(n > 0 && *p && *p == *q)
    n--, p++, q++;
  if(n == 0)
    return 0;
  return (uint8)*p - (uint8)*q;
}