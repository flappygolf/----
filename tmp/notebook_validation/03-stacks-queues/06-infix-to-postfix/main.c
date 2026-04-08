#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#define OP_STACK_CAPACITY 128

int isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

int isOperatorChar(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

int precedence(char op) {
    if (op == '+' || op == '-') {
        return 1;
    }
    if (op == '*' || op == '/') {
        return 2;
    }
    return 0;
}

int infixToPostfix(const char* infix, char* output, int capacity) {
    // 提示：运算符栈里只放括号和运算符，数字直接写入 output。
    // 处理右括号时，记得把左括号弹掉但不要输出它。

    // ========== START ==========

    char stack[OP_STACK_CAPACITY];
    int top = -1;
    int outLen = 0;
    int i = 0;

    while (infix[i] != '\0') {
        char ch = infix[i];

        if (ch == ' ') {
            i++;
            continue;
        }

        if (isDigitChar(ch)) {
            if (outLen + 1 >= capacity) {
                return -1;
            }
            output[outLen] = ch;
            outLen++;
        } else if (ch == '(') {
            if (top + 1 >= OP_STACK_CAPACITY) {
                return -1;
            }
            top++;
            stack[top] = ch;
        } else if (ch == ')') {
            while (top >= 0 && stack[top] != '(') {
                if (outLen + 1 >= capacity) {
                    return -1;
                }
                output[outLen] = stack[top];
                outLen++;
                top--;
            }
            if (top < 0 || stack[top] != '(') {
                return -1;
            }
            top--;
        } else if (isOperatorChar(ch)) {
            while (top >= 0 && isOperatorChar(stack[top]) &&
                   precedence(stack[top]) >= precedence(ch)) {
                if (outLen + 1 >= capacity) {
                    return -1;
                }
                output[outLen] = stack[top];
                outLen++;
                top--;
            }
            if (top + 1 >= OP_STACK_CAPACITY) {
                return -1;
            }
            top++;
            stack[top] = ch;
        } else {
            return -1;
        }

        i++;
    }

    while (top >= 0) {
        if (stack[top] == '(' || stack[top] == ')') {
            return -1;
        }
        if (outLen + 1 >= capacity) {
            return -1;
        }
        output[outLen] = stack[top];
        outLen++;
        top--;
    }

    if (outLen >= capacity) {
        return -1;
    }
    output[outLen] = '\0';
    return outLen;


    // ==========  END  ==========
}

int main(void) {
    char output[128];

    printf("开始评测：中缀转后缀\n");

    assert(infixToPostfix("1+2*3", output, 128) == 5 && "测试失败：转换长度应为 5");
    assert(strcmp(output, "123*+") == 0 && "测试失败：1+2*3 应转换为 123*+");

    assert(infixToPostfix("(1+2)*3", output, 128) == 5 && "测试失败：转换长度应为 5");
    assert(strcmp(output, "12+3*") == 0 && "测试失败：(1+2)*3 应转换为 12+3*");

    assert(infixToPostfix("8/(4-2)", output, 128) == 5 && "测试失败：转换长度应为 5");
    assert(strcmp(output, "842-/") == 0 && "测试失败：8/(4-2) 应转换为 842-/");

    assert(infixToPostfix("(1+2", output, 128) == -1 && "测试失败：括号不匹配时应返回 -1");

    printf("测试通过：中缀转后缀\n");
    return 0;
}


