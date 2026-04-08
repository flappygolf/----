# 二分查找变体：第一个大于等于目标值

**[Markdown Cell: 题目与图解]**

* **题目：** 寻找第一个大于等于目标值的位置
* **目标：** 在升序数组中返回第一个 `arr[i] >= target` 的下标；若不存在则返回 `size`，这也正是插入位置。
* **图解思路：**

```text
数组: [1, 3, 5, 7]

target=6:
第一个 >= 6 的元素是 7，索引为 3

target=8:
没有元素 >= 8
返回 size=4，表示应插入到末尾
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
```

**[Code Cell 2: 玩家填空区]**

```c
int firstGreaterOrEqual(const int* arr, int size, int target) {
    // 提示：把答案看成“最靠左的满足条件的位置”。
    // 当 arr[mid] 已经满足条件时，答案可能还在左边。

    // ========== START ==========

    return size;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {1, 3, 5, 7};
    int b[] = {2, 2, 2, 4, 4, 9};

    printf("开始评测：第一个大于等于目标值\n");

    assert(firstGreaterOrEqual(a, 4, 0) == 0 && "测试失败：0 的插入位置应为 0");
    assert(firstGreaterOrEqual(a, 4, 1) == 0 && "测试失败：1 的位置应为 0");
    assert(firstGreaterOrEqual(a, 4, 6) == 3 && "测试失败：6 的插入位置应为 3");
    assert(firstGreaterOrEqual(a, 4, 8) == 4 && "测试失败：8 的插入位置应为 size");
    assert(firstGreaterOrEqual(b, 6, 2) == 0 && "测试失败：2 的第一个大于等于位置应为 0");
    assert(firstGreaterOrEqual(b, 6, 3) == 3 && "测试失败：3 的第一个大于等于位置应为 3");
    assert(firstGreaterOrEqual(NULL, 0, 5) == 0 && "测试失败：空数组插入位置应为 0");

    printf("测试通过：第一个大于等于目标值\n");
    return 0;
}
```
