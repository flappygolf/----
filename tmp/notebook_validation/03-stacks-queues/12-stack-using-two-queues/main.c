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

int popTwoQueueStack(struct TwoQueueStack* stack, int* out) {
    // 提示：把 active 中前 size-1 个元素转移到 buffer。
    // 弹出最后一个元素后，再交换 active 和 buffer。

    // ========== START ==========

    int moved;
    struct Queue temp;

    if (stack->active.size == 0) {
        return 0;
    }

    while (stack->active.size > 1) {
        dequeueQueue(&stack->active, &moved);
        enqueueQueue(&stack->buffer, moved);
    }

    dequeueQueue(&stack->active, out);

    temp = stack->active;
    stack->active = stack->buffer;
    stack->buffer = temp;

    return 1;


    // ==========  END  ==========
}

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


