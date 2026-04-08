# 栈进阶应用：最小栈

**[Markdown Cell: 题目与图解]**

* **题目：** 维护支持 `getMin` 的最小栈
* **目标：** 实现 `minStackPush`，让每次入栈后都能在 `O(1)` 时间获取当前最小值。
* **图解思路：**

```text
data: [3, 5, 2, 4]
mins: [3, 3, 2, 2]

mins[i] 表示压入 data[i] 后，整个栈的最小值。
这样 getMin 只需读取 mins[top]。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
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
```

**[Code Cell 2: 玩家填空区]**

```c
int minStackPush(struct MinStack* stack, int value) {
    // 提示：mins[top] 记录“到当前位置为止”的最小值。
    // 新元素入栈后，新的最小值是“旧最小值”和 value 的较小者。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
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
```
