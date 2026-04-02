#include "userio.h"
#include "userlib.h"

/* ========== 工具函数 ========== */

// 清屏（VT100 转义序列）
static void clear_screen(void)
{
    printf("\033[2J\033[H");
}

// 格式化输出 HH:MM:SS
static void print_time(int hours, int minutes, int seconds)
{
    printf("%d%d:%d%d:%d%d",
           hours / 10, hours % 10,
           minutes / 10, minutes % 10,
           seconds / 10, seconds % 10);
}

// 将总秒数拆成 h, m, s
static void seconds_to_hms(int total, int *h, int *m, int *s)
{
    *h = total / 3600;
    *m = (total % 3600) / 60;
    *s = total % 60;
}

// 非阻塞读取一个字符，没有输入返回 0
static char try_getc(void)
{
    return (char)uart(UART_GETC, 0);
}

/* ========== 秒表 (Stopwatch) ========== */

static void stopwatch(void)
{
    int elapsed = 0; // 已过秒数
    int running = 0; // 0=暂停, 1=运行
    int h, m, s;

    clear_screen();
    printf("=== Stopwatch ===\n");
    printf("[s] Start/Pause  [r] Reset  [q] Quit\n\n");
    printf("  00:00:00\n");

    while (1)
    {
        char c = try_getc();

        if (c == 'q' || c == 'Q')
            return;

        if (c == 's' || c == 'S')
            running = !running;

        if (c == 'r' || c == 'R')
        {
            elapsed = 0;
            running = 0;
            clear_screen();
            printf("=== Stopwatch ===\n");
            printf("[s] Start/Pause  [r] Reset  [q] Quit\n\n");
            printf("  00:00:00  [RESET]\n");
        }

        if (running)
        {
            // sleep 10 ticks = 1 秒（1 tick = 100ms）
            sleep(10);
            elapsed++;

            seconds_to_hms(elapsed, &h, &m, &s);
            clear_screen();
            printf("=== Stopwatch ===\n");
            printf("[s] Start/Pause  [r] Reset  [q] Quit\n\n");
            printf("  ");
            print_time(h, m, s);
            printf("  [RUNNING]\n");
        }
        else
        {
            // 暂停时也要 sleep 一下，避免忙等
            sleep(2); // 200ms 轮询
        }
    }
}

/* ========== 倒计时 (Countdown Timer) ========== */

static void countdown(void)
{
    int total_seconds = 0;
    int mm = 0, ss = 0;

    clear_screen();
    printf("=== Countdown Timer ===\n");
    printf("Enter minutes: ");
    scanf("%d", &mm);
    printf("Enter seconds: ");
    scanf("%d", &ss);

    total_seconds = mm * 60 + ss;

    if (total_seconds <= 0)
    {
        printf("Invalid time!\n");
        sleep(20);
        return;
    }

    int remaining = total_seconds;
    int paused = 0;
    int h, m, s;

    while (remaining > 0)
    {
        char c = try_getc();

        if (c == 'q' || c == 'Q')
            return;

        if (c == 'p' || c == 'P')
            paused = !paused;

        if (!paused)
        {
            seconds_to_hms(remaining, &h, &m, &s);
            clear_screen();
            printf("=== Countdown Timer ===\n");
            printf("[p] Pause/Resume  [q] Quit\n\n");
            printf("  ");
            print_time(h, m, s);
            printf("  [COUNTING]\n");

            sleep(10); // 1 秒
            remaining--;
        }
        else
        {
            seconds_to_hms(remaining, &h, &m, &s);
            clear_screen();
            printf("=== Countdown Timer ===\n");
            printf("[p] Pause/Resume  [q] Quit\n\n");
            printf("  ");
            print_time(h, m, s);
            printf("  [PAUSED]\n");

            sleep(2); // 200ms 轮询
        }
    }

    // 倒计时结束
    clear_screen();
    printf("=== Countdown Timer ===\n\n");
    printf("  00:00:00\n\n");
    printf("  >>> TIME'S UP! <<<\n\n");

    // 闪烁提示 5 次
    for (int i = 0; i < 10; i++)
    {
        if (i % 2 == 0)
            printf("\a"); // 蜂鸣（如果终端支持）
        sleep(5);         // 500ms

        char c = try_getc();
        if (c == 'q' || c == 'Q')
            return;
    }
}

/* ========== 时钟 (Clock) ========== */

static void clock_display(void)
{
    int hh = 0, mm = 0, ss = 0;

    clear_screen();
    printf("=== Clock ===\n");
    printf("Set start time (no RTC, manual set)\n");
    printf("Enter hours (0-23): ");
    scanf("%d", &hh);
    printf("Enter minutes (0-59): ");
    scanf("%d", &mm);
    printf("Enter seconds (0-59): ");
    scanf("%d", &ss);

    // 转为总秒数便于递增
    int total = hh * 3600 + mm * 60 + ss;
    int h, m, s;

    while (1)
    {
        char c = try_getc();
        if (c == 'q' || c == 'Q')
            return;

        seconds_to_hms(total % 86400, &h, &m, &s); // 86400 = 24h

        clear_screen();
        printf("=== Clock ===\n");
        printf("[q] Quit\n\n");
        printf("  ");
        print_time(h, m, s);
        printf("\n");

        sleep(10); // 1 秒
        total++;
    }
}

/* ========== 主菜单 ========== */

int main(void)
{
    while (1)
    {
        clear_screen();
        printf("╔══════════════════════════╗\n");
        printf("║      CLOCK PROGRAM       ║\n");
        printf("╠══════════════════════════╣\n");
        printf("║  1. Clock (时钟)         ║\n");
        printf("║  2. Stopwatch (秒表)     ║\n");
        printf("║  3. Countdown (倒计时)   ║\n");
        printf("║  0. Exit (退出)          ║\n");
        printf("╚══════════════════════════╝\n");
        printf("\nChoose: ");

        int choice = 0;
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            clock_display();
            break;
        case 2:
            stopwatch();
            break;
        case 3:
            countdown();
            break;
        case 0:
            printf("Bye!\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
            sleep(10);
            break;
        }
    }

    return 0;
}