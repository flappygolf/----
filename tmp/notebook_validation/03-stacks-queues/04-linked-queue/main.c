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

int dequeueLinkedQueue(struct LinkedQueue* queue, int* out) {
    // 提示：先保存旧队头，再让 front 前移。
    // 如果删掉的是最后一个结点，rear 也要同步置空。

    // ========== START ==========

    struct Node* node;
    if (queue->front == NULL) {
        return 0;
    }
    node = queue->front;
    *out = node->value;
    queue->front = node->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(node);
    return 1;


    // ==========  END  ==========
}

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


