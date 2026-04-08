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

int enqueueArrayQueue(struct ArrayQueue* queue, int value) {
    // 提示：顺序队列把新元素放在 data[size] 处。
    // 写入后再把 size 增加 1。

    // ========== START ==========

    if (queue->size >= ARRAY_QUEUE_CAPACITY) {
        return 0;
    }
    queue->data[queue->size] = value;
    queue->size++;
    return 1;


    // ==========  END  ==========
}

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


