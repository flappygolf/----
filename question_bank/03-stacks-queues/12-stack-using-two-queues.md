# 队列进阶应用：两个队列实现栈的出栈

**[Markdown Cell: 题目与图解]**

* **题目：** 用两个队列实现栈的出栈操作
* **目标：** 实现 `popTwoQueueStack`，成功出栈返回 `1`，栈空返回 `0`。
* **图解思路：**

```text
active: [10, 20, 30]   <- 30 是栈顶
buffer: []

出栈时：
把 active 中前 n-1 个元素转移到 buffer
active 剩下的最后一个元素就是“栈顶”

弹出后交换 active 和 buffer 的角色
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TWO_QUEUE_CAPACITY 16

struct Queue {
    int data[TWO_QUEUE_CAPACITY];
    int front;
    int size;
};

struct TwoQueueStack {
    struct Queue active;
    struct Queue buffer;
};

void initQueue(struct Queue* queue) {
    queue->front = 0;
    queue->size = 0;
}

int enqueueQueue(struct Queue* queue, int value) {
    int index;
    if (queue->size >= TWO_QUEUE_CAPACITY) {
        return 0;
    }
    index = (queue->front + queue->size) % TWO_QUEUE_CAPACITY;
    queue->data[index] = value;
    queue->size++;
    return 1;
}

int dequeueQueue(struct Queue* queue, int* out) {
    if (queue->size == 0) {
        return 0;
    }
    *out = queue->data[queue->front];
    queue->front = (queue->front + 1) % TWO_QUEUE_CAPACITY;
    queue->size--;
    return 1;
}

void initTwoQueueStack(struct TwoQueueStack* stack) {
    initQueue(&stack->active);
    initQueue(&stack->buffer);
}

int pushTwoQueueStack(struct TwoQueueStack* stack, int value) {
    return enqueueQueue(&stack->active, value);
}
```

**[Code Cell 2: 玩家填空区]**

```c
int popTwoQueueStack(struct TwoQueueStack* stack, int* out) {
    // 提示：把 active 中前 size-1 个元素转移到 buffer。
    // 弹出最后一个元素后，再交换 active 和 buffer。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct TwoQueueStack stack;
    int out;

    initTwoQueueStack(&stack);

    printf("开始评测：两个队列实现栈\n");

    assert(pushTwoQueueStack(&stack, 10) == 1 && "测试失败：10 应入栈成功");
    assert(pushTwoQueueStack(&stack, 20) == 1 && "测试失败：20 应入栈成功");
    assert(pushTwoQueueStack(&stack, 30) == 1 && "测试失败：30 应入栈成功");

    assert(popTwoQueueStack(&stack, &out) == 1 && out == 30 && "测试失败：第一次出栈应得到 30");
    assert(popTwoQueueStack(&stack, &out) == 1 && out == 20 && "测试失败：第二次出栈应得到 20");

    assert(pushTwoQueueStack(&stack, 40) == 1 && "测试失败：40 应入栈成功");
    assert(popTwoQueueStack(&stack, &out) == 1 && out == 40 && "测试失败：第三次出栈应得到 40");
    assert(popTwoQueueStack(&stack, &out) == 1 && out == 10 && "测试失败：第四次出栈应得到 10");
    assert(popTwoQueueStack(&stack, &out) == 0 && "测试失败：空栈出栈应返回 0");

    printf("测试通过：两个队列实现栈\n");
    return 0;
}
```
