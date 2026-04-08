# 经典指针操作：原地反转单向链表

**[Markdown Cell: 题目与图解]**

* **题目：** 原地反转单向链表
* **目标：** 给定链表头指针，返回反转后的新头结点。
* **图解思路：**

```text
初始：
NULL <- 1 -> 2 -> 3 -> NULL
        ^
       cur

每一步做三件事：
1. 暂存 next
2. cur->next 指向 prev
3. prev 和 cur 同步前进

最终：
NULL <- 1 <- 2 <- 3
                  ^
                new head
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct Node {
    int value;
    struct Node* next;
};

struct Node* createNode(int value) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    assert(node != NULL && "内存分配失败：createNode");
    node->value = value;
    node->next = NULL;
    return node;
}

struct Node* buildList(const int* arr, int size) {
    int i;
    struct Node* head = NULL;
    struct Node* tail = NULL;
    for (i = 0; i < size; ++i) {
        struct Node* node = createNode(arr[i]);
        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void assertListEquals(struct Node* head, const int* expected, int size) {
    int i = 0;
    struct Node* cur = head;
    while (cur != NULL && i < size) {
        assert(cur->value == expected[i] && "测试失败：反转后的链表顺序不正确");
        cur = cur->next;
        ++i;
    }
    assert(i == size && "测试失败：链表长度不足");
    assert(cur == NULL && "测试失败：链表长度超出预期");
}

void freeList(struct Node* head) {
    while (head != NULL) {
        struct Node* next = head->next;
        free(head);
        head = next;
    }
}
```

**[Code Cell 2: 玩家填空区]**

```c
struct Node* reverseList(struct Node* head) {
    // 提示：本题不申请新结点，只做指针重连。
    // 重点是处理好 prev、cur、next 三个角色。

    // ========== START ==========

    return NULL;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {1, 2, 3, 4};
    int expectedA[] = {4, 3, 2, 1};
    int b[] = {9};
    int expectedB[] = {9};
    struct Node* listA = buildList(a, 4);
    struct Node* listB = buildList(b, 1);
    struct Node* listC = NULL;

    printf("开始评测：原地反转链表\n");

    listA = reverseList(listA);
    assertListEquals(listA, expectedA, 4);

    listB = reverseList(listB);
    assertListEquals(listB, expectedB, 1);

    listC = reverseList(listC);
    assert(listC == NULL && "测试失败：空链表反转后应仍为空");

    freeList(listA);
    freeList(listB);

    printf("测试通过：原地反转链表\n");
    return 0;
}
```
