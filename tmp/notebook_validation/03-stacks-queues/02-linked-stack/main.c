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

int popLinkedStack(struct LinkedStack* stack, int* out) {
    // 提示：空栈时不能解引用 top。
    // 非空时先取值，再移动 top，最后释放旧结点。

    // ========== START ==========

    struct Node* node;
    if (stack->top == NULL) {
        return 0;
    }
    node = stack->top;
    *out = node->value;
    stack->top = node->next;
    free(node);
    return 1;


    // ==========  END  ==========
}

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


