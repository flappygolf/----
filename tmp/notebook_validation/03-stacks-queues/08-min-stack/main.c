#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MIN_STACK_CAPACITY 16

struct MinStack {
    int data[MIN_STACK_CAPACITY];
    int mins[MIN_STACK_CAPACITY];
    int top;
};

void initMinStack(struct MinStack* stack) {
    stack->top = -1;
}

int minStackPop(struct MinStack* stack, int* out) {
    if (stack->top < 0) {
        return 0;
    }
    *out = stack->data[stack->top];
    stack->top--;
    return 1;
}

int minStackGetMin(const struct MinStack* stack) {
    assert(stack->top >= 0 && "测试失败：空栈不能获取最小值");
    return stack->mins[stack->top];
}

int minStackPush(struct MinStack* stack, int value) {
    // 提示：mins[top] 记录“到当前位置为止”的最小值。
    // 新元素入栈后，新的最小值是“旧最小值”和 value 的较小者。

    // ========== START ==========

    if (stack->top + 1 >= MIN_STACK_CAPACITY) {
        return 0;
    }

    stack->top++;
    stack->data[stack->top] = value;

    if (stack->top == 0 || value < stack->mins[stack->top - 1]) {
        stack->mins[stack->top] = value;
    } else {
        stack->mins[stack->top] = stack->mins[stack->top - 1];
    }

    return 1;


    // ==========  END  ==========
}

int main(void) {
    struct MinStack stack;
    int out;

    initMinStack(&stack);

    printf("开始评测：最小栈\n");

    assert(minStackPush(&stack, 3) == 1 && "测试失败：3 应入栈成功");
    assert(minStackGetMin(&stack) == 3 && "测试失败：当前最小值应为 3");

    assert(minStackPush(&stack, 5) == 1 && "测试失败：5 应入栈成功");
    assert(minStackGetMin(&stack) == 3 && "测试失败：当前最小值仍应为 3");

    assert(minStackPush(&stack, 2) == 1 && "测试失败：2 应入栈成功");
    assert(minStackGetMin(&stack) == 2 && "测试失败：当前最小值应更新为 2");

    assert(minStackPush(&stack, 2) == 1 && "测试失败：重复最小值应入栈成功");
    assert(minStackGetMin(&stack) == 2 && "测试失败：当前最小值应仍为 2");

    assert(minStackPop(&stack, &out) == 1 && out == 2 && "测试失败：第一次出栈应得到 2");
    assert(minStackGetMin(&stack) == 2 && "测试失败：仍有一个 2 在栈中，最小值应保持 2");

    assert(minStackPop(&stack, &out) == 1 && out == 2 && "测试失败：第二次出栈应得到 2");
    assert(minStackGetMin(&stack) == 3 && "测试失败：最小值应回退为 3");

    printf("测试通过：最小栈\n");
    return 0;
}


