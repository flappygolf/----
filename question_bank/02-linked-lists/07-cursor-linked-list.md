# 游标实现：数组模拟链表头插法

**[Markdown Cell: 题目与图解]**

* **题目：** 用数组模拟链表并从空闲链表中分配结点
* **目标：** 实现 `cursorPushFront`，从空闲链表取一个空槽，把新值头插到游标链表中；若容量已满则返回 `-1`。
* **图解思路：**

```text
head = 2
freeHead = 3

nodes[2] : value=20, next=5
nodes[3] : 空闲, next=4

执行头插 99 后：
1. 取出 freeHead=3
2. 写入 value=99
3. nodes[3].next = 原 head(2)
4. head = 3

数组下标就像“指针”，freeHead 串起所有空闲槽位。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define CURSOR_CAPACITY 8
#define NIL -1

struct CursorNode {
    int value;
    int next;
};

struct CursorList {
    struct CursorNode nodes[CURSOR_CAPACITY];
    int head;
    int freeHead;
};

void initCursorList(struct CursorList* list) {
    int i;
    list->head = NIL;
    list->freeHead = 0;
    for (i = 0; i < CURSOR_CAPACITY - 1; ++i) {
        list->nodes[i].next = i + 1;
    }
    list->nodes[CURSOR_CAPACITY - 1].next = NIL;
}

int countFreeSlots(const struct CursorList* list) {
    int count = 0;
    int cur = list->freeHead;
    while (cur != NIL) {
        ++count;
        cur = list->nodes[cur].next;
    }
    return count;
}

void assertCursorListEquals(const struct CursorList* list, const int* expected, int size) {
    int i = 0;
    int cur = list->head;
    while (cur != NIL && i < size) {
        assert(list->nodes[cur].value == expected[i] && "测试失败：游标链表内容不正确");
        cur = list->nodes[cur].next;
        ++i;
    }
    assert(i == size && "测试失败：游标链表长度不足");
    assert(cur == NIL && "测试失败：游标链表长度超出预期");
}
```

**[Code Cell 2: 玩家填空区]**

```c
int cursorPushFront(struct CursorList* list, int value) {
    // 提示：freeHead 指向下一个可用槽位。
    // 先从空闲链表摘下一个槽，再把它接到业务链表头部。

    // ========== START ==========

    return NIL;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct CursorList list;
    int expected1[] = {30, 20, 10};
    int i;

    initCursorList(&list);

    printf("开始评测：游标链表头插法\n");

    assert(cursorPushFront(&list, 10) != NIL && "测试失败：第一次头插应成功");
    assert(cursorPushFront(&list, 20) != NIL && "测试失败：第二次头插应成功");
    assert(cursorPushFront(&list, 30) != NIL && "测试失败：第三次头插应成功");
    assertCursorListEquals(&list, expected1, 3);
    assert(countFreeSlots(&list) == 5 && "测试失败：空闲槽位数量应减少到 5");

    for (i = 0; i < 5; ++i) {
        assert(cursorPushFront(&list, 100 + i) != NIL && "测试失败：容量未满时应持续分配成功");
    }

    assert(countFreeSlots(&list) == 0 && "测试失败：此时应无空闲槽位");
    assert(cursorPushFront(&list, 999) == NIL && "测试失败：容量满时应返回 NIL");

    printf("测试通过：游标链表头插法\n");
    return 0;
}
```
