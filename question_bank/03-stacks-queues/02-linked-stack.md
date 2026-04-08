# 栈的链表实现：出栈

**[Markdown Cell: 题目与图解]**

* **题目：** 链式栈的出栈操作
* **目标：** 实现 `popLinkedStack`，若栈非空则弹出栈顶元素写入 `out` 并返回 `1`，否则返回 `0`。
* **图解思路：**

```text
top -> 30 -> 20 -> 10 -> NULL

pop 后：
top -> 20 -> 10 -> NULL
out = 30

关键点：
1. 保存旧栈顶
2. top 后移
3. 释放旧栈顶，防止内存泄漏
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct Node {
    int value;
    struct Node* next;
};

struct LinkedStack {
    struct Node* top;
};

void initLinkedStack(struct LinkedStack* stack) {
    stack->top = NULL;
}

void pushLinkedStack(struct LinkedStack* stack, int value) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    assert(node != NULL && "内存分配失败：pushLinkedStack");
    node->value = value;
    node->next = stack->top;
    stack->top = node;
}

void freeLinkedStack(struct LinkedStack* stack) {
    while (stack->top != NULL) {
        struct Node* next = stack->top->next;
        free(stack->top);
        stack->top = next;
    }
}
```

**[Code Cell 2: 玩家填空区]**

```c
int popLinkedStack(struct LinkedStack* stack, int* out) {
    // 提示：空栈时不能解引用 top。
    // 非空时先取值，再移动 top，最后释放旧结点。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct LinkedStack stack;
    int out;

    initLinkedStack(&stack);
    pushLinkedStack(&stack, 10);
    pushLinkedStack(&stack, 20);
    pushLinkedStack(&stack, 30);

    printf("开始评测：链式栈出栈\n");

    assert(popLinkedStack(&stack, &out) == 1 && out == 30 && "测试失败：第一次出栈应得到 30");
    assert(popLinkedStack(&stack, &out) == 1 && out == 20 && "测试失败：第二次出栈应得到 20");
    assert(popLinkedStack(&stack, &out) == 1 && out == 10 && "测试失败：第三次出栈应得到 10");
    assert(popLinkedStack(&stack, &out) == 0 && "测试失败：空栈出栈应返回 0");
    assert(stack.top == NULL && "测试失败：空栈时 top 应为 NULL");

    freeLinkedStack(&stack);

    printf("测试通过：链式栈出栈\n");
    return 0;
}
```
