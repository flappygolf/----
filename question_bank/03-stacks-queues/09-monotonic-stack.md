# 栈进阶应用：单调栈求右侧第一个更大元素

**[Markdown Cell: 题目与图解]**

* **题目：** 对数组中每个元素，找到它右侧第一个更大的值
* **目标：** 实现 `nextGreaterRight`，若右侧不存在更大值，则对应位置写入 `-1`。
* **图解思路：**

```text
数组: [2, 1, 5, 3]

从左到右维护“单调递减栈”（栈里存下标）：
1. 当前值若大于栈顶对应值，就能为栈顶结算答案
2. 不断弹栈，直到栈重新保持单调

结果: [5, 5, -1, -1]
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void assertArrayEquals(const int* actual, const int* expected, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        assert(actual[i] == expected[i] && "测试失败：单调栈结果不正确");
    }
}
```

**[Code Cell 2: 玩家填空区]**

```c
void nextGreaterRight(const int* arr, int size, int* result) {
    // 提示：栈中保存“还没有找到答案”的下标。
    // 当前值一旦更大，就可以为若干栈顶元素结算答案。

    // ========== START ==========


    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {2, 1, 5, 3};
    int resultA[4];
    int expectedA[] = {5, 5, -1, -1};

    int b[] = {4, 7, 3, 8, 2};
    int resultB[5];
    int expectedB[] = {7, 8, 8, -1, -1};

    int c[] = {9, 8, 7};
    int resultC[3];
    int expectedC[] = {-1, -1, -1};

    printf("开始评测：单调栈\n");

    nextGreaterRight(a, 4, resultA);
    assertArrayEquals(resultA, expectedA, 4);

    nextGreaterRight(b, 5, resultB);
    assertArrayEquals(resultB, expectedB, 5);

    nextGreaterRight(c, 3, resultC);
    assertArrayEquals(resultC, expectedC, 3);

    printf("测试通过：单调栈\n");
    return 0;
}
```
