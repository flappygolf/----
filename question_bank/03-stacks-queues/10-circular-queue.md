# 队列进阶应用：循环队列入队

**[Markdown Cell: 题目与图解]**

* **题目：** 带 `size` 的循环队列入队操作
* **目标：** 实现 `enqueueCircularQueue`，在固定容量环形缓冲区中完成入队，成功返回 `1`，队满返回 `0`。
* **图解思路：**

```text
容量 = 5
front = 3
rear  = 1
size  = 3

数组逻辑顺序可能跨越尾部：
[40, _, _, 10, 20]
          ^       ^
        front    rear

rear 每次前进都要对容量取模。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define CIRCULAR_QUEUE_CAPACITY 5

struct CircularQueue {
    int data[CIRCULAR_QUEUE_CAPACITY];
    int front;
    int rear;
    int size;
};

void initCircularQueue(struct CircularQueue* queue) {
    queue->front = 0;
    queue->rear = 0;
    queue->size = 0;
}

int dequeueCircularQueue(struct CircularQueue* queue, int* out) {
    if (queue->size == 0) {
        return 0;
    }
    *out = queue->data[queue->front];
    queue->front = (queue->front + 1) % CIRCULAR_QUEUE_CAPACITY;
    queue->size--;
    return 1;
}
```

**[Code Cell 2: 玩家填空区]**

```c
int enqueueCircularQueue(struct CircularQueue* queue, int value) {
    // 提示：入队时把 value 写到 rear 指向的位置，再让 rear 环形前进。
    // 队满的判断条件是 size 是否已经达到容量上限。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct CircularQueue queue;
    int out;

    initCircularQueue(&queue);

    printf("开始评测：循环队列入队\n");

    assert(enqueueCircularQueue(&queue, 10) == 1 && "测试失败：10 应入队成功");
    assert(enqueueCircularQueue(&queue, 20) == 1 && "测试失败：20 应入队成功");
    assert(enqueueCircularQueue(&queue, 30) == 1 && "测试失败：30 应入队成功");

    assert(dequeueCircularQueue(&queue, &out) == 1 && out == 10 && "测试失败：应先出队 10");
    assert(dequeueCircularQueue(&queue, &out) == 1 && out == 20 && "测试失败：应再出队 20");

    assert(enqueueCircularQueue(&queue, 40) == 1 && "测试失败：40 应入队成功");
    assert(enqueueCircularQueue(&queue, 50) == 1 && "测试失败：50 应入队成功");
    assert(enqueueCircularQueue(&queue, 60) == 1 && "测试失败：60 应入队成功");
    assert(enqueueCircularQueue(&queue, 70) == 1 && "测试失败：70 应入队成功");
    assert(enqueueCircularQueue(&queue, 80) == 0 && "测试失败：循环队列已满时应返回 0");

    assert(dequeueCircularQueue(&queue, &out) == 1 && out == 30 && "测试失败：应按 FIFO 出队 30");
    assert(dequeueCircularQueue(&queue, &out) == 1 && out == 40 && "测试失败：应按 FIFO 出队 40");

    printf("测试通过：循环队列入队\n");
    return 0;
}
```
