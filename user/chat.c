#include "userlib.h"
#include "userio.h"

int main()
{
    sleep(10);
    printf("\033[2J\033[H");
    printf("听见你说\n");
    printf("A. 朝阳起又落\n");
    printf("B. 外战看滔博\n");
    printf("C. 叽里咕噜说什么呢\n\n");

    char choice[16];
    printf("请选择 (A/B/C): ");
    scanf("%s", choice);

    if (choice[0] == 'A' || choice[0] == 'a')
    {
        printf("\n所有人，保持歌词正确\n");
    }
    else if (choice[0] == 'B' || choice[0] == 'b')
    {
        printf("\n我们会创造新的历史\n");
    }
    else if (choice[0] == 'C' || choice[0] == 'c')
    {
        printf("\n你挂了，这是坏结局\n");
    }
    else
    {
        printf("\n无效选择\n");
    }

    printf("\n对话结束。\n");
    exit();
}
