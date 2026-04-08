#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int lastEqual(const int* arr, int size, int target) {
    // 提示：命中目标后继续向右半边逼近。
    // 想想什么条件下 mid 就已经是最后一个 target。

    // ========== START ==========

    if (arr == NULL || size <= 0) {
        return -1;
    }
    {
        int left = 0;
        int right = size - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] < target) {
                left = mid + 1;
            } else if (arr[mid] > target) {
                right = mid - 1;
            } else {
                if (mid == size - 1 || arr[mid + 1] != target) {
                    return mid;
                }
                left = mid + 1;
            }
        }
    }
    return -1;


    // ==========  END  ==========
}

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


