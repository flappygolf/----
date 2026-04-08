#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int firstEqual(const int* arr, int size, int target) {
    // 提示：当 arr[mid] == target 时，不要急着返回。
    // 你需要继续保留左侧区间，逼近真正的左边界。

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
                if (mid == 0 || arr[mid - 1] != target) {
                    return mid;
                }
                right = mid - 1;
            }
        }
    }
    return -1;


    // ==========  END  ==========
}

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


