#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int firstGreaterOrEqual(const int* arr, int size, int target) {
    // 提示：把答案看成“最靠左的满足条件的位置”。
    // 当 arr[mid] 已经满足条件时，答案可能还在左边。

    // ========== START ==========

    if (arr == NULL || size <= 0) {
        return size;
    }
    {
        int left = 0;
        int right = size - 1;
        int answer = size;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] >= target) {
                answer = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        return answer;
    }


    // ==========  END  ==========
}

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


