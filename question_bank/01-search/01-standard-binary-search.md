# 标准二分查找

**[Markdown Cell: 题目与图解]**

* **题目：** 标准二分查找
* **目标：** 在升序数组中查找目标值，若存在则返回下标，否则返回 `-1`。
* **图解思路：**

```text
数组: [1, 3, 5, 7, 9, 11, 13]
索引:  0  1  2  3  4   5   6

left=0, right=6
mid=(0+6)/2=3 -> arr[3]=7

若 target < 7:
left ...... mid-1

若 target > 7:
mid+1 ...... right

每一步都排除一半区间，直到找到或区间为空。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void printArray(const int* arr, int size) {
    int i;
    printf("[");
    for (i = 0; i < size; ++i) {
        printf("%d", arr[i]);
        if (i + 1 < size) {
            printf(", ");
        }
    }
    printf("]");
}
```

**[Code Cell 2: 玩家填空区]**

```c
int binarySearch(const int* arr, int size, int target) {
    // 提示：保持搜索区间为闭区间 [left, right]。
    // 每次比较后只保留一定可能含有答案的一半。

    // ========== START ==========

    return -1;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {1, 3, 5, 7, 9, 11, 13};
    int b[] = {4};
    int c[] = {2, 4, 6, 8, 10, 12};

    printf("开始评测：标准二分查找\n");

    assert(binarySearch(a, 7, 1) == 0 && "测试失败：应找到首元素 1");
    assert(binarySearch(a, 7, 7) == 3 && "测试失败：应找到中间元素 7");
    assert(binarySearch(a, 7, 13) == 6 && "测试失败：应找到尾元素 13");
    assert(binarySearch(a, 7, 8) == -1 && "测试失败：8 不存在，应返回 -1");
    assert(binarySearch(b, 1, 4) == 0 && "测试失败：单元素数组命中失败");
    assert(binarySearch(b, 1, 5) == -1 && "测试失败：单元素数组未命中失败");
    assert(binarySearch(c, 6, -2) == -1 && "测试失败：小于最小值时应返回 -1");
    assert(binarySearch(c, 6, 99) == -1 && "测试失败：大于最大值时应返回 -1");
    assert(binarySearch(NULL, 0, 3) == -1 && "测试失败：空数组应返回 -1");

    printf("测试通过：标准二分查找\n");
    return 0;
}
```
