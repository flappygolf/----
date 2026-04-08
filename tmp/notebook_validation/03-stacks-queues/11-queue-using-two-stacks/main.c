#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TWO_STACK_CAPACITY 16

struct Stack {
    int data[TWO_STACK_CAPACITY];
    int top;
};

struct TwoStackQueue {
    struct Stack in;
    struct Stack out;
};

void initStack(struct Stack* stack) {
    stack->top = -1;
}

int stackIsEmpty(const struct Stack* stack) {
    return stack->top < 0;
}

int stackPush(struct Stack* stack, int value) {
    if (stack->top + 1 >= TWO_STACK_CAPACITY) {
        return 0;
    }
    stack->top++;
    stack->data[stack->top] = value;
    return 1;
}

int stackPop(struct Stack* stack, int* out) {
    if (stackIsEmpty(stack)) {
        return 0;
    }
    *out = stack->data[stack->top];
    stack->top--;
    return 1;
}

void initTwoStackQueue(struct TwoStackQueue* queue) {
    initStack(&queue->in);
    initStack(&queue->out);
}

int enqueueTwoStackQueue(struct TwoStackQueue* queue, int value) {
    return stackPush(&queue->in, value);
}

int dequeueTwoStackQueue(struct TwoStackQueue* queue, int* out) {
    // 提示：只有在 out 为空时，才把 in 的内容整体倒过去。
    // 倒完之后，直接从 out 弹出即可得到最早入队的元素。

    // ========== START ==========

    int value;

    if (stackIsEmpty(&queue->out)) {
        while (stackPop(&queue->in, &value)) {
            if (!stackPush(&queue->out, value)) {
                return 0;
            }
        }
    }

    return stackPop(&queue->out, out);


    // ==========  END  ==========
}

int main(void) {
    struct TwoStackQueue queue;
    int out;

    initTwoStackQueue(&queue);

    printf("开始评测：两个栈实现队列\n");

    assert(enqueueTwoStackQueue(&queue, 10) == 1 && "测试失败：10 应入队成功");
    assert(enqueueTwoStackQueue(&queue, 20) == 1 && "测试失败：20 应入队成功");
    assert(enqueueTwoStackQueue(&queue, 30) == 1 && "测试失败：30 应入队成功");

    assert(dequeueTwoStackQueue(&queue, &out) == 1 && out == 10 && "测试失败：第一次出队应得到 10");
    assert(dequeueTwoStackQueue(&queue, &out) == 1 && out == 20 && "测试失败：第二次出队应得到 20");

    assert(enqueueTwoStackQueue(&queue, 40) == 1 && "测试失败：40 应入队成功");
    assert(dequeueTwoStackQueue(&queue, &out) == 1 && out == 30 && "测试失败：第三次出队应得到 30");
    assert(dequeueTwoStackQueue(&queue, &out) == 1 && out == 40 && "测试失败：第四次出队应得到 40");
    assert(dequeueTwoStackQueue(&queue, &out) == 0 && "测试失败：空队列出队应返回 0");

    printf("测试通过：两个栈实现队列\n");
    return 0;
}


