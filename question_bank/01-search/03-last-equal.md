# 二分查找变体：最后一个等于目标值

**[Markdown Cell: 题目与图解]**

* **题目：** 寻找最后一个等于目标值的位置
* **目标：** 在可能含有重复元素的升序数组中，返回目标值最后一次出现的下标；若不存在则返回 `-1`。
* **图解思路：**

```text
数组: [1, 2, 2, 2, 4, 6]
索引:  0  1  2  3  4  5

当 arr[mid] == target 时，
答案可能在 mid，也可能在右边。

所以需要继续向右压缩，直到确认右边界。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
```

**[Code Cell 2: 玩家填空区]**

```c
int lastEqual(const int* arr, int size, int target) {
    // 提示：命中目标后继续向右半边逼近。
    // 想想什么条件下 mid 就已经是最后一个 target。

    // ========== START ==========

    return -1;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {1, 2, 2, 2, 4, 6};
    int b[] = {5, 5, 5, 5, 5};
    int c[] = {1, 3, 5, 7};

    printf("开始评测：最后一个等于目标值\n");

    assert(lastEqual(a, 6, 2) == 3 && "测试失败：2 的最后一次出现应为索引 3");
    assert(lastEqual(a, 6, 1) == 0 && "测试失败：1 的最后一次出现应为索引 0");
    assert(lastEqual(a, 6, 6) == 5 && "测试失败：6 的最后一次出现应为索引 5");
    assert(lastEqual(a, 6, 9) == -1 && "测试失败：9 不存在，应返回 -1");
    assert(lastEqual(b, 5, 5) == 4 && "测试失败：全重复数组右边界应为 4");
    assert(lastEqual(c, 4, 1) == 0 && "测试失败：1 的最后一次出现应为索引 0");
    assert(lastEqual(NULL, 0, 7) == -1 && "测试失败：空数组应返回 -1");

    printf("测试通过：最后一个等于目标值\n");
    return 0;
}
```
