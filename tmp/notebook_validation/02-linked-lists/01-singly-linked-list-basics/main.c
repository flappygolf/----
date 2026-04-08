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

void appendValue(struct Node* dummy, int value) {
    struct Node* cur = dummy;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = createNode(value);
}

void assertListEquals(struct Node* dummy, const int* expected, int size) {
    int i = 0;
    struct Node* cur = dummy->next;
    while (cur != NULL && i < size) {
        assert(cur->value == expected[i] && "测试失败：链表元素值不符合预期");
        cur = cur->next;
        ++i;
    }
    assert(i == size && "测试失败：链表长度不足");
    assert(cur == NULL && "测试失败：链表长度超出预期");
}

void freeListWithDummy(struct Node* dummy) {
    struct Node* cur = dummy;
    while (cur != NULL) {
        struct Node* next = cur->next;
        free(cur);
        cur = next;
    }
}

int deleteFirstValue(struct Node* dummy, int target) {
    // 提示：让 prev 从虚拟头节点开始走。
    // 当 prev->next 命中目标时，断链、重连并释放被删结点。

    // ========== START ==========

    if (dummy == NULL) {
        return 0;
    }
    {
        struct Node* prev = dummy;
        while (prev->next != NULL) {
            if (prev->next->value == target) {
                struct Node* toDelete = prev->next;
                prev->next = toDelete->next;
                free(toDelete);
                return 1;
            }
            prev = prev->next;
        }
    }
    return 0;


    // ==========  END  ==========
}

int main(void) {
    struct Node* dummy = createNode(0);
    int expected1[] = {5, 7, 9};
    int expected2[] = {5, 9};
    int expected3[] = {5};

    appendValue(dummy, 3);
    appendValue(dummy, 5);
    appendValue(dummy, 7);
    appendValue(dummy, 9);

    printf("开始评测：单向链表基础删除\n");

    assert(deleteFirstValue(dummy, 3) == 1 && "测试失败：删除首元结点应成功");
    assertListEquals(dummy, expected1, 3);

    assert(deleteFirstValue(dummy, 7) == 1 && "测试失败：删除中间结点应成功");
    assertListEquals(dummy, expected2, 2);

    assert(deleteFirstValue(dummy, 9) == 1 && "测试失败：删除尾结点应成功");
    assertListEquals(dummy, expected3, 1);

    assert(deleteFirstValue(dummy, 42) == 0 && "测试失败：删除不存在元素应返回 0");
    assertListEquals(dummy, expected3, 1);

    assert(deleteFirstValue(dummy, 5) == 1 && "测试失败：删除最后一个真实结点应成功");
    assert(dummy->next == NULL && "测试失败：链表此时应为空");

    freeListWithDummy(dummy);

    printf("测试通过：单向链表基础删除\n");
    return 0;
}


