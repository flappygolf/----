# 栈的数组实现：入栈

**[Markdown Cell: 题目与图解]**

* **题目：** 固定容量数组栈的入栈操作
* **目标：** 实现 `pushArrayStack`，成功入栈返回 `1`，栈满返回 `0`。
* **图解思路：**

```text
top = 1
data = [10, 20, _, _, _]

push 30 后：
top = 2
data = [10, 20, 30, _, _]

关键点：
1. 先判断是否已满
2. top 向上移动后写入新值
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define STACK_CAPACITY 5

struct ArrayStack {
    int data[STACK_CAPACITY];
    int top;
};

void initArrayStack(struct ArrayStack* stack) {
    stack->top = -1;
}

int popArrayStack(struct ArrayStack* stack, int* out) {
    if (stack->top < 0) {
        return 0;
    }
    *out = stack->data[stack->top];
    stack->top--;
    return 1;
}
```

**[Code Cell 2: 玩家填空区]**

```c
int pushArrayStack(struct ArrayStack* stack, int value) {
    // 提示：数组栈是否已满，取决于 top 是否到达最后一个合法下标。
    // 入栈时先更新 top，再写入 value。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct ArrayStack stack;
    int out;

    initArrayStack(&stack);

    printf("开始评测：数组栈入栈\n");

    assert(pushArrayStack(&stack, 10) == 1 && "测试失败：第一次入栈应成功");
    assert(pushArrayStack(&stack, 20) == 1 && "测试失败：第二次入栈应成功");
    assert(pushArrayStack(&stack, 30) == 1 && "测试失败：第三次入栈应成功");
    assert(stack.top == 2 && "测试失败：top 应更新为 2");

    assert(pushArrayStack(&stack, 40) == 1 && "测试失败：第四次入栈应成功");
    assert(pushArrayStack(&stack, 50) == 1 && "测试失败：第五次入栈应成功");
    assert(pushArrayStack(&stack, 60) == 0 && "测试失败：栈满后应返回 0");

    assert(popArrayStack(&stack, &out) == 1 && out == 50 && "测试失败：应后进先出弹出 50");
    assert(popArrayStack(&stack, &out) == 1 && out == 40 && "测试失败：应后进先出弹出 40");

    printf("测试通过：数组栈入栈\n");
    return 0;
}
```
