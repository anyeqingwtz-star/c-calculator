#include <stdio.h>
#include <string.h>
#include "calc.h"

int main(void) {
    char line[100];
    char name[16];
    double a, b;
    char op;

    printf("命令行计算器（运算：+ - * / %% ^，函数：sqrt abs，输入 q 退出）\n");

    while (1) {
        printf("> ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        if (line[0] == 'q') {
            break;
        }

        if (sscanf(line, "%lf %c %lf", &a, &op, &b) == 3) {
            /* 格式一：数字 符号 数字，例如 3 + 4 */
            switch (op) {
                case '+':
                    printf("结果：%g\n", add(a, b));
                    break;
                case '-':
                    printf("结果：%g\n", sub(a, b));
                    break;
                case '*':
                    printf("结果：%g\n", mul(a, b));
                    break;
                case '/':
                    if (b == 0) {
                        printf("错误：除数不能为 0\n");
                    } else {
                        printf("结果：%g\n", divide(a, b));
                    }
                    break;
                case '%':
                    if (b == 0) {
                        printf("错误：除数不能为 0\n");
                    } else {
                        printf("结果：%g\n", mod(a, b));
                    }
                    break;
                case '^':
                    printf("结果：%g\n", power(a, b));
                    break;
                default:
                    printf("不支持的运算符：%c\n", op);
                    break;
            }
        } else if (sscanf(line, "%15s %lf", name, &a) == 2) {
            /* 格式二：函数名 数字，例如 sqrt 16 */
            if (strcmp(name, "sqrt") == 0) {
                if (a < 0) {
                    printf("错误：不能对负数开平方\n");
                } else {
                    printf("结果：%g\n", square_root(a));
                }
            } else if (strcmp(name, "abs") == 0) {
                printf("结果：%g\n", absolute(a));
            } else {
                printf("不支持的函数：%s\n", name);
            }
        } else {
            printf("输入格式不对，请重试\n");
        }
    }

    printf("再见！\n");
    return 0;
}