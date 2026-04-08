# 双向循环链表基础：删除指定结点

**[Markdown Cell: 题目与图解]**

* **题目：** 在带哨兵结点的双向循环链表中删除指定结点
* **目标：** 实现 `deleteNode`，删除指定真实结点并释放内存；如果传入 `NULL` 或哨兵结点则不做处理。
* **图解思路：**

```text
sentinel <-> 10 <-> 20 <-> 30 <-> sentinel
                ^
              node=20

删除后：
sentinel <-> 10 <-> 30 <-> sentinel

需要同时修复两条链：
node->prev->next = node->next
node->next->prev = node->prev
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct DNode {
    int value;
    struct DNode* prev;
    struct DNode* next;
};

struct DNode* createSentinel(void) {
    struct DNode* sentinel = (struct DNode*)malloc(sizeof(struct DNode));
    assert(sentinel != NULL && "内存分配失败：createSentinel");
    sentinel->value = 0;
    sentinel->prev = sentinel;
    sentinel->next = sentinel;
    return sentinel;
}

void appendTail(struct DNode* sentinel, int value) {
    struct DNode* node = (struct DNode*)malloc(sizeof(struct DNode));
    struct DNode* tail = sentinel->prev;
    assert(node != NULL && "内存分配失败：appendTail");
    node->value = value;
    node->next = sentinel;
    node->prev = tail;
    tail->next = node;
    sentinel->prev = node;
}

void assertDListEquals(struct DNode* sentinel, const int* expected, int size) {
    int i = 0;
    struct DNode* cur = sentinel->next;
    while (cur != sentinel && i < size) {
        assert(cur->value == expected[i] && "测试失败：双向循环链表元素不符合预期");
        assert(cur->next->prev == cur && "测试失败：prev 指针断裂");
        cur = cur->next;
        ++i;
    }
    assert(i == size && "测试失败：双向循环链表长度不足");
    assert(cur == sentinel && "测试失败：双向循环链表长度超出预期");
}

void freeDList(struct DNode* sentinel) {
    struct DNode* cur = sentinel->next;
    while (cur != sentinel) {
        struct DNode* next = cur->next;
        free(cur);
        cur = next;
    }
    free(sentinel);
}
```

**[Code Cell 2: 玩家填空区]**

```c
void deleteNode(struct DNode* sentinel, struct DNode* node) {
    // 提示：先排除 NULL 和哨兵结点。
    // 真正删除时要同时修改前驱和后继两个方向的链接。

    // ========== START ==========


    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct DNode* sentinel = createSentinel();
    struct DNode* first;
    struct DNode* second;
    struct DNode* third;
    int expected1[] = {10, 30};
    int expected2[] = {30};

    appendTail(sentinel, 10);
    appendTail(sentinel, 20);
    appendTail(sentinel, 30);

    first = sentinel->next;
    second = first->next;
    third = second->next;

    printf("开始评测：双向循环链表删除\n");

    deleteNode(sentinel, second);
    assertDListEquals(sentinel, expected1, 2);

    deleteNode(sentinel, first);
    assertDListEquals(sentinel, expected2, 1);

    deleteNode(sentinel, sentinel);
    assertDListEquals(sentinel, expected2, 1);

    deleteNode(sentinel, third);
    assert(sentinel->next == sentinel && "测试失败：删除最后一个真实结点后应只剩哨兵");
    assert(sentinel->prev == sentinel && "测试失败：prev 应回到哨兵自身");

    deleteNode(sentinel, NULL);
    assert(sentinel->next == sentinel && "测试失败：空指针删除不应破坏链表");

    freeDList(sentinel);

    printf("测试通过：双向循环链表删除\n");
    return 0;
}
```
