# 队列的链表实现：出队

**[Markdown Cell: 题目与图解]**

* **题目：** 链式队列的出队操作
* **目标：** 实现 `dequeueLinkedQueue`，若队列非空则出队队头元素写入 `out` 并返回 `1`，否则返回 `0`。
* **图解思路：**

```text
front -> 10 -> 20 -> 30 -> NULL
rear  ------------------^

出队后：
front -> 20 -> 30 -> NULL

当最后一个元素也被弹出时：
front = NULL
rear  = NULL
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

struct LinkedQueue {
    struct Node* front;
    struct Node* rear;
};

void initLinkedQueue(struct LinkedQueue* queue) {
    queue->front = NULL;
    queue->rear = NULL;
}

void enqueueLinkedQueue(struct LinkedQueue* queue, int value) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    assert(node != NULL && "内存分配失败：enqueueLinkedQueue");
    node->value = value;
    node->next = NULL;
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
}

void freeLinkedQueue(struct LinkedQueue* queue) {
    while (queue->front != NULL) {
        struct Node* next = queue->front->next;
        free(queue->front);
        queue->front = next;
    }
    queue->rear = NULL;
}
```

**[Code Cell 2: 玩家填空区]**

```c
int dequeueLinkedQueue(struct LinkedQueue* queue, int* out) {
    // 提示：先保存旧队头，再让 front 前移。
    // 如果删掉的是最后一个结点，rear 也要同步置空。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct LinkedQueue queue;
    int out;

    initLinkedQueue(&queue);
    enqueueLinkedQueue(&queue, 10);
    enqueueLinkedQueue(&queue, 20);
    enqueueLinkedQueue(&queue, 30);

    printf("开始评测：链式队列出队\n");

    assert(dequeueLinkedQueue(&queue, &out) == 1 && out == 10 && "测试失败：第一次出队应得到 10");
    assert(queue.front != NULL && queue.front->value == 20 && "测试失败：front 应指向 20");

    assert(dequeueLinkedQueue(&queue, &out) == 1 && out == 20 && "测试失败：第二次出队应得到 20");
    assert(dequeueLinkedQueue(&queue, &out) == 1 && out == 30 && "测试失败：第三次出队应得到 30");
    assert(queue.front == NULL && queue.rear == NULL && "测试失败：队空时 front/rear 都应为 NULL");

    assert(dequeueLinkedQueue(&queue, &out) == 0 && "测试失败：空队列出队应返回 0");

    freeLinkedQueue(&queue);

    printf("测试通过：链式队列出队\n");
    return 0;
}
```
