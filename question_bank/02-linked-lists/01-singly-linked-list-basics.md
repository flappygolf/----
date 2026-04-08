# 单向链表基础：带虚拟头节点删除首个目标值

**[Markdown Cell: 题目与图解]**

* **题目：** 删除单向链表中第一个等于目标值的结点
* **目标：** 给定带虚拟头节点的单向链表，删除第一个值等于 `target` 的真实结点，成功删除返回 `1`，否则返回 `0`。
* **图解思路：**

```text
dummy -> 3 -> 5 -> 7 -> 9
          ^
         prev

当 target=3 时：
dummy -> 5 -> 7 -> 9

关键点：
1. prev 总是指向待检查结点的前一个结点
2. 使用 dummy 后，删除首元结点不需要额外特判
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
```

**[Code Cell 2: 玩家填空区]**

```c
int deleteFirstValue(struct Node* dummy, int target) {
    // 提示：让 prev 从虚拟头节点开始走。
    // 当 prev->next 命中目标时，断链、重连并释放被删结点。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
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
```
