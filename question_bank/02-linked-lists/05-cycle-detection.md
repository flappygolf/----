# 快慢指针：判断链表是否有环

**[Markdown Cell: 题目与图解]**

* **题目：** 使用 Floyd 判圈算法检测链表环
* **目标：** 若链表存在环则返回 `1`，否则返回 `0`。
* **图解思路：**

```text
无环：
1 -> 2 -> 3 -> NULL

有环：
1 -> 2 -> 3 -> 4
     ^         |
     |_________|

slow 每次走 1 步，fast 每次走 2 步。
若链表有环，两者终会在环中相遇。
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

void connectTailToIndex(struct Node* head, int index) {
    int i = 0;
    struct Node* tail = head;
    struct Node* target = NULL;
    while (tail != NULL && tail->next != NULL) {
        if (i == index) {
            target = tail;
        }
        tail = tail->next;
        ++i;
    }
    if (tail != NULL && i == index) {
        target = tail;
    }
    if (tail != NULL) {
        tail->next = target;
    }
}

void breakCycle(struct Node* head) {
    struct Node* slow = head;
    struct Node* fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            struct Node* entry = head;
            while (entry != slow) {
                entry = entry->next;
                slow = slow->next;
            }
            while (slow->next != entry) {
                slow = slow->next;
            }
            slow->next = NULL;
            return;
        }
    }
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
int hasCycle(struct Node* head) {
    // 提示：让 slow 和 fast 同时从 head 出发。
    // 如果 fast 先碰到 NULL，则说明不存在环。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    int a[] = {1, 2, 3, 4, 5};
    int b[] = {8, 9, 10};
    struct Node* listA = buildList(a, 5);
    struct Node* listB = buildList(b, 3);
    struct Node* listC = createNode(42);

    printf("开始评测：链表判环\n");

    assert(hasCycle(listA) == 0 && "测试失败：普通链表不应判定为有环");

    connectTailToIndex(listB, 1);
    assert(hasCycle(listB) == 1 && "测试失败：带环链表应判定为有环");

    listC->next = listC;
    assert(hasCycle(listC) == 1 && "测试失败：自环链表应判定为有环");

    assert(hasCycle(NULL) == 0 && "测试失败：空链表不应判定为有环");

    breakCycle(listB);
    listC->next = NULL;

    freeList(listA);
    freeList(listB);
    freeList(listC);

    printf("测试通过：链表判环\n");
    return 0;
}
```
