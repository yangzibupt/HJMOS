#include <stdarg.h>
#include <stdint.h>

#define UART0 0x10000000L

static void myput(char c){
    // putchar(c);
    *(volatile uint8_t*)UART0=c;
}

static void printint(int d){
    if(d<0){
        myput('-');
        d=-d;
    }
    if(d/10){
        printint(d/10);
        myput((d%10)+'0');
    }else{
        myput(d+'0');
    }

}
static void printchars(char* s){
    if(s==0){
        s="(null)";
    }
    while(*s!=0){
        myput(*s);
        s++;
    }
}
//支持%d,%s,%c,%%
int myprintf(char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int i = 0;
    
    while (fmt[i] != '\0') {
        if (fmt[i] != '%') {
            myput(fmt[i]);
        } else {
            i++; 
            if (fmt[i] == '\0') { 
                myput('%');
                break;
            }
            switch (fmt[i]) {
                case 'd': {
                    int d = va_arg(args, int);
                    printint(d);
                    break;
                }
                case 's': {
                    char *s = va_arg(args, char*);
                    printchars(s);
                    break;
                }
                case 'c': {
                    int c = va_arg(args, int);
                    myput((char)c);
                    break;
                }
                case '%': {
                    myput('%');
                    break;
                }
                default: {
                    myput('%');
                    myput(fmt[i]);
                }
            }
        }
        i++;
    }
    
    va_end(args);
    return 0;
}