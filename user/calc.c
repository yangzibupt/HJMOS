#include "userlib.h"
#include "userio.h"
#include "ustring.h"

#define MAX_EXPR 128

static int is_digit(char c)
{
    return c >= '0' && c <= '9';
}

static int is_operator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

static int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

static int apply_op(int a, int b, char op)
{
    switch (op)
    {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        if (b == 0)
        {
            printf("Error: Division by zero\n");
            return 0;
        }
        return a / b;
    default:
        return 0;
    }
}

static int evaluate(char *expr)
{
    int values[64];
    int ops[64];
    int val_top = -1;
    int op_top = -1;

    int i = 0;
    while (expr[i] != '\0')
    {
        if (expr[i] == ' ')
        {
            i++;
            continue;
        }

        if (expr[i] == '(')
        {
            ops[++op_top] = expr[i];
            i++;
        }
        else if (is_digit(expr[i]))
        {
            int val = 0;
            while (expr[i] != '\0' && is_digit(expr[i]))
            {
                val = val * 10 + (expr[i] - '0');
                i++;
            }
            values[++val_top] = val;
        }
        else if (expr[i] == ')')
        {
            while (op_top >= 0 && ops[op_top] != '(')
            {
                int val2 = values[val_top--];
                int val1 = values[val_top--];
                char op = ops[op_top--];
                values[++val_top] = apply_op(val1, val2, op);
            }
            if (op_top >= 0)
                op_top--;
            i++;
        }
        else if (is_operator(expr[i]))
        {
            while (op_top >= 0 && precedence(ops[op_top]) >= precedence(expr[i]))
            {
                int val2 = values[val_top--];
                int val1 = values[val_top--];
                char op = ops[op_top--];
                values[++val_top] = apply_op(val1, val2, op);
            }
            ops[++op_top] = expr[i];
            i++;
        }
        else
        {
            printf("Error: Invalid character '%c'\n", expr[i]);
            return 0;
        }
    }

    while (op_top >= 0)
    {
        int val2 = values[val_top--];
        int val1 = values[val_top--];
        char op = ops[op_top--];
        values[++val_top] = apply_op(val1, val2, op);
    }

    return values[val_top];
}

int main()
{
    printf("\033[2J\033[H");
    printf("Simple Calculator\n");
    printf("Supports: +, -, *, /, (, )\n");
    printf("Type 'exit' to quit\n\n");

    char expr[MAX_EXPR];

    while (1)
    {
        printf("> ");

        int len = uart_gets_blocking();
        if (len <= 0)
            continue;

        if (len >= MAX_EXPR)
            len = MAX_EXPR - 1;

        for (int i = 0; i < len; i++)
            expr[i] = ((char *)BUFFER)[i];
        expr[len] = '\0';

        if (strncmp(expr, "exit", sizeof(exit)) == 0)
        {
            printf("Goodbye!\n");
            exit();
        }

        int result = evaluate(expr);
        printf("= %d\n", result);
    }

    exit();
}