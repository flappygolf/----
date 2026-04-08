# 二分查找变体：第一个等于目标值

**[Markdown Cell: 题目与图解]**

* **题目：** 寻找第一个等于目标值的位置
* **目标：** 在可能含有重复元素的升序数组中，返回目标值第一次出现的下标；若不存在则返回 `-1`。
* **图解思路：**

```text
数组: [1, 2, 2, 2, 4, 6]
索引:  0  1  2  3  4  5

找到 arr[mid] == target 后不能立刻结束，
还要继续向左侧压缩，确认左边是否仍有 target。

例如 target=2:
最终答案应是索引 1，而不是 2 或 3。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
```

**[Code Cell 2: 玩家填空区]**

```c
int firstEqual(const int* arr, int size, int target) {
    // 提示：当 arr[mid] == target 时，不要急着返回。
    // 你需要继续保留左侧区间，逼近真正的左边界。

    // ========== START ==========

    return -1;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {1, 2, 2, 2, 4, 6};
    int b[] = {3, 3, 3, 3};
    int c[] = {1, 3, 5, 7};

    printf("开始评测：第一个等于目标值\n");

    assert(firstEqual(a, 6, 2) == 1 && "测试失败：2 的第一次出现应为索引 1");
    assert(firstEqual(a, 6, 1) == 0 && "测试失败：1 的第一次出现应为索引 0");
    assert(firstEqual(a, 6, 6) == 5 && "测试失败：6 的第一次出现应为索引 5");
    assert(firstEqual(a, 6, 5) == -1 && "测试失败：5 不存在，应返回 -1");
    assert(firstEqual(b, 4, 3) == 0 && "测试失败：全重复数组左边界应为 0");
    assert(firstEqual(c, 4, 7) == 3 && "测试失败：7 的第一次出现应为索引 3");
    assert(firstEqual(NULL, 0, 7) == -1 && "测试失败：空数组应返回 -1");

    printf("测试通过：第一个等于目标值\n");
    return 0;
}
```
