#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define INT_STACK_CAPACITY 128

int isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

int evaluatePostfix(const char* expr) {
    // 提示：遇到数字直接入栈。
    // 遇到运算符时，先弹出右操作数，再弹出左操作数。

    // ========== START ==========

    int stack[INT_STACK_CAPACITY];
    int top = -1;
    int i = 0;

    while (expr[i] != '\0') {
        char ch = expr[i];
        if (isDigitChar(ch)) {
            top++;
            stack[top] = ch - '0';
        } else {
            int right;
            int left;
            int value;
            right = stack[top];
            top--;
            left = stack[top];
            top--;

            if (ch == '+') {
                value = left + right;
            } else if (ch == '-') {
                value = left - right;
            } else if (ch == '*') {
                value = left * right;
            } else {
                value = left / right;
            }

            top++;
            stack[top] = value;
        }
        i++;
    }

    return stack[top];


    // ==========  END  ==========
}

int main(void) {
    printf("开始评测：后缀表达式求值\n");

    assert(evaluatePostfix("23+") == 5 && "测试失败：23+ 的结果应为 5");
    assert(evaluatePostfix("23+4*") == 20 && "测试失败：(2+3)*4 的结果应为 20");
    assert(evaluatePostfix("82/3-") == 1 && "测试失败：8/2-3 的结果应为 1");
    assert(evaluatePostfix("52+83-*") == 35 && "测试失败：(5+2)*(8-3) 的结果应为 35");
    assert(evaluatePostfix("93-2*") == 12 && "测试失败：(9-3)*2 的结果应为 12");

    printf("测试通过：后缀表达式求值\n");
    return 0;
}


