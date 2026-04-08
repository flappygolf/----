# 队列的数组实现：入队

**[Markdown Cell: 题目与图解]**

* **题目：** 固定容量顺序队列的入队操作
* **目标：** 实现 `enqueueArrayQueue`，成功入队返回 `1`，队满返回 `0`。
* **图解思路：**

```text
size = 3
data = [10, 20, 30, _, _]

enqueue 40 后：
size = 4
data = [10, 20, 30, 40, _]

基础顺序队列这里用“前移数组”的方式出队，
重点先掌握 FIFO，再在后续专题学习循环队列优化。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define ARRAY_QUEUE_CAPACITY 5

struct ArrayQueue {
    int data[ARRAY_QUEUE_CAPACITY];
    int size;
};

void initArrayQueue(struct ArrayQueue* queue) {
    queue->size = 0;
}

int dequeueArrayQueue(struct ArrayQueue* queue, int* out) {
    int i;
    if (queue->size == 0) {
        return 0;
    }
    *out = queue->data[0];
    for (i = 1; i < queue->size; ++i) {
        queue->data[i - 1] = queue->data[i];
    }
    queue->size--;
    return 1;
}
```

**[Code Cell 2: 玩家填空区]**

```c
int enqueueArrayQueue(struct ArrayQueue* queue, int value) {
    // 提示：顺序队列把新元素放在 data[size] 处。
    // 写入后再把 size 增加 1。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct ArrayQueue queue;
    int out;

    initArrayQueue(&queue);

    printf("开始评测：数组队列入队\n");

    assert(enqueueArrayQueue(&queue, 10) == 1 && "测试失败：第一次入队应成功");
    assert(enqueueArrayQueue(&queue, 20) == 1 && "测试失败：第二次入队应成功");
    assert(enqueueArrayQueue(&queue, 30) == 1 && "测试失败：第三次入队应成功");
    assert(queue.size == 3 && "测试失败：队列长度应为 3");

    assert(dequeueArrayQueue(&queue, &out) == 1 && out == 10 && "测试失败：应先出队 10");
    assert(dequeueArrayQueue(&queue, &out) == 1 && out == 20 && "测试失败：应再出队 20");

    assert(enqueueArrayQueue(&queue, 40) == 1 && "测试失败：仍有空间时应入队成功");
    assert(enqueueArrayQueue(&queue, 50) == 1 && "测试失败：仍有空间时应入队成功");
    assert(enqueueArrayQueue(&queue, 60) == 1 && "测试失败：仍有空间时应入队成功");
    assert(enqueueArrayQueue(&queue, 70) == 1 && "测试失败：补满最后一个空位时应成功");
    assert(enqueueArrayQueue(&queue, 80) == 0 && "测试失败：队满后应返回 0");

    printf("测试通过：数组队列入队\n");
    return 0;
}
```
