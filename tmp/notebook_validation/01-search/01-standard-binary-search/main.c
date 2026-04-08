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

int binarySearch(const int* arr, int size, int target) {
    // 提示：保持搜索区间为闭区间 [left, right]。
    // 每次比较后只保留一定可能含有答案的一半。

    // ========== START ==========

    if (arr == NULL || size <= 0) {
        return -1;
    }
    {
        int left = 0;
        int right = size - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) {
                return mid;
            }
            if (arr[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
    }
    return -1;


    // ==========  END  ==========
}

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


