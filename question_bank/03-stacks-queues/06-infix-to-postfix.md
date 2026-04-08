# 栈进阶应用：中缀表达式转后缀表达式

**[Markdown Cell: 题目与图解]**

* **题目：** 将中缀表达式转换为后缀表达式
* **目标：** 实现 `infixToPostfix`，将只包含单个数字、`+ - * /` 和圆括号的中缀表达式转为后缀表达式，成功返回输出长度，失败返回 `-1`。
* **图解思路：**

```text
中缀： (1+2)*3

扫描规则：
1. 数字：直接输出
2. 左括号：入栈
3. 运算符：把优先级更高或相等的栈顶运算符弹出到输出
4. 右括号：弹出直到遇到左括号

输出：12+3*
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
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
```

**[Code Cell 2: 玩家填空区]**

```c
int infixToPostfix(const char* infix, char* output, int capacity) {
    // 提示：运算符栈里只放括号和运算符，数字直接写入 output。
    // 处理右括号时，记得把左括号弹掉但不要输出它。

    // ========== START ==========

    return -1;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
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
```
