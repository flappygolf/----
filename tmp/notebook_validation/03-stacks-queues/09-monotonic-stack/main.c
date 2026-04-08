#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void assertArrayEquals(const int* actual, const int* expected, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        assert(actual[i] == expected[i] && "测试失败：单调栈结果不正确");
    }
}

void nextGreaterRight(const int* arr, int size, int* result) {
    // 提示：栈中保存“还没有找到答案”的下标。
    // 当前值一旦更大，就可以为若干栈顶元素结算答案。

    // ========== START ==========

    int stack[128];
    int top = -1;
    int i;

    for (i = 0; i < size; ++i) {
        result[i] = -1;
    }

    for (i = 0; i < size; ++i) {
        while (top >= 0 && arr[i] > arr[stack[top]]) {
            result[stack[top]] = arr[i];
            top--;
        }
        top++;
        stack[top] = i;
    }


    // ==========  END  ==========
}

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


