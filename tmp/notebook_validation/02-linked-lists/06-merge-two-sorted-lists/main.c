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
        assert(cur->value == expected[i] && "测试失败：合并结果不正确");
        cur = cur->next;
        ++i;
    }
    assert(i == size && "测试失败：合并结果长度不足");
    assert(cur == NULL && "测试失败：合并结果长度超出预期");
}

void freeList(struct Node* head) {
    while (head != NULL) {
        struct Node* next = head->next;
        free(head);
        head = next;
    }
}

struct Node* mergeTwoSortedLists(struct Node* l1, struct Node* l2) {
    // 提示：可以准备一个虚拟头节点 dummy 来统一处理接链动作。
    // 每次都把较小值对应的结点接到结果链表尾部。

    // ========== START ==========

    struct Node dummy;
    struct Node* tail = &dummy;
    dummy.next = NULL;

    while (l1 != NULL && l2 != NULL) {
        if (l1->value <= l2->value) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }

    if (l1 != NULL) {
        tail->next = l1;
    } else {
        tail->next = l2;
    }

    return dummy.next;


    // ==========  END  ==========
}

int main(void) {
    int a[] = {1, 4, 7};
    int b[] = {2, 3, 9};
    int expected1[] = {1, 2, 3, 4, 7, 9};
    int c[] = {1, 1, 5};
    int d[] = {1, 2, 2, 8};
    int expected2[] = {1, 1, 1, 2, 2, 5, 8};
    struct Node* merged;

    printf("开始评测：合并两个有序链表\n");

    merged = mergeTwoSortedLists(buildList(a, 3), buildList(b, 3));
    assertListEquals(merged, expected1, 6);
    freeList(merged);

    merged = mergeTwoSortedLists(buildList(c, 3), buildList(d, 4));
    assertListEquals(merged, expected2, 7);
    freeList(merged);

    merged = mergeTwoSortedLists(NULL, NULL);
    assert(merged == NULL && "测试失败：两个空链表合并后应为空");

    merged = mergeTwoSortedLists(NULL, buildList(b, 3));
    assertListEquals(merged, b, 3);
    freeList(merged);

    printf("测试通过：合并两个有序链表\n");
    return 0;
}


