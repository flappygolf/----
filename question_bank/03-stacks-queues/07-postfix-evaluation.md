# 栈进阶应用：后缀表达式求值

**[Markdown Cell: 题目与图解]**

* **题目：** 计算后缀表达式的值
* **目标：** 实现 `evaluatePostfix`，表达式只包含单个数字和 `+ - * /` 四则运算符。
* **图解思路：**

```text
后缀：23+4*

扫描过程：
2 入栈
3 入栈
+ : 弹出 3 和 2，计算 2+3=5，再把 5 入栈
4 入栈
* : 弹出 4 和 5，计算 5*4=20，再把 20 入栈

最后栈顶就是答案
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define INT_STACK_CAPACITY 128

int isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}
```

**[Code Cell 2: 玩家填空区]**

```c
int evaluatePostfix(const char* expr) {
    // 提示：遇到数字直接入栈。
    // 遇到运算符时，先弹出右操作数，再弹出左操作数。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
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
```
