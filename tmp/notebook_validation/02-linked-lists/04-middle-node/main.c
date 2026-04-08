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

void freeList(struct Node* head) {
    while (head != NULL) {
        struct Node* next = head->next;
        free(head);
        head = next;
    }
}

struct Node* findMiddle(struct Node* head) {
    // 提示：让 fast 每次走两步，slow 每次走一步。
    // 想清楚 while 条件，才能稳定地返回“右中点”。

    // ========== START ==========

    struct Node* slow = head;
    struct Node* fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;


    // ==========  END  ==========
}

int main(void) {
    int a[] = {1, 2, 3, 4, 5};
    int b[] = {10, 20, 30, 40};
    int c[] = {7};
    struct Node* listA = buildList(a, 5);
    struct Node* listB = buildList(b, 4);
    struct Node* listC = buildList(c, 1);
    struct Node* mid;

    printf("开始评测：快慢指针找中点\n");

    mid = findMiddle(listA);
    assert(mid != NULL && mid->value == 3 && "测试失败：奇数长度链表中点应为 3");

    mid = findMiddle(listB);
    assert(mid != NULL && mid->value == 30 && "测试失败：偶数长度链表右中点应为 30");

    mid = findMiddle(listC);
    assert(mid != NULL && mid->value == 7 && "测试失败：单结点链表中点应为 7");

    mid = findMiddle(NULL);
    assert(mid == NULL && "测试失败：空链表中点应为 NULL");

    freeList(listA);
    freeList(listB);
    freeList(listC);

    printf("测试通过：快慢指针找中点\n");
    return 0;
}


