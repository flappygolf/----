# 树的表示：列表表示法添加孩子结点

**[Markdown Cell: 题目与图解]**

* **题目：** 用孩子链表表示一棵树，并为指定父结点添加孩子
* **目标：** 实现 `addChildEdge`，把 `child` 追加到 `parent` 的孩子链表末尾；成功返回 `1`，非法输入返回 `0`。
* **图解思路：**

```text
children[0] -> 1 -> 2 -> NULL
children[1] -> 3 -> NULL

这表示：
0 的孩子有 1、2
1 的孩子有 3

本题核心是：每个父结点都维护一条自己的孩子单链表。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TREE_LIST_MAX 10

struct ChildNode {
    int child;
    struct ChildNode* next;
};

struct TreeList {
    int vertexCount;
    struct ChildNode* children[TREE_LIST_MAX];
};

void initTreeList(struct TreeList* tree, int vertexCount) {
    int i;
    tree->vertexCount = vertexCount;
    for (i = 0; i < TREE_LIST_MAX; ++i) {
        tree->children[i] = NULL;
    }
}

int childCount(const struct TreeList* tree, int parent) {
    int count = 0;
    struct ChildNode* cur = tree->children[parent];
    while (cur != NULL) {
        ++count;
        cur = cur->next;
    }
    return count;
}

void freeTreeList(struct TreeList* tree) {
    int i;
    for (i = 0; i < tree->vertexCount; ++i) {
        struct ChildNode* cur = tree->children[i];
        while (cur != NULL) {
            struct ChildNode* next = cur->next;
            free(cur);
            cur = next;
        }
        tree->children[i] = NULL;
    }
}
```

**[Code Cell 2: 玩家填空区]**

```c
int addChildEdge(struct TreeList* tree, int parent, int child) {
    // 提示：先校验 parent 和 child 是否在合法编号范围内。
    // 追加到链表末尾，能更直观地保持孩子加入顺序。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct TreeList tree;
    struct ChildNode* cur;

    initTreeList(&tree, 6);

    printf("开始评测：树的列表表示法\n");

    assert(addChildEdge(&tree, 0, 1) == 1 && "测试失败：0->1 应添加成功");
    assert(addChildEdge(&tree, 0, 2) == 1 && "测试失败：0->2 应添加成功");
    assert(addChildEdge(&tree, 1, 3) == 1 && "测试失败：1->3 应添加成功");
    assert(addChildEdge(&tree, 1, 4) == 1 && "测试失败：1->4 应添加成功");
    assert(addChildEdge(&tree, 2, 5) == 1 && "测试失败：2->5 应添加成功");
    assert(addChildEdge(&tree, 10, 1) == 0 && "测试失败：非法父结点应返回 0");

    assert(childCount(&tree, 0) == 2 && "测试失败：结点 0 应有 2 个孩子");
    assert(childCount(&tree, 1) == 2 && "测试失败：结点 1 应有 2 个孩子");
    assert(childCount(&tree, 2) == 1 && "测试失败：结点 2 应有 1 个孩子");

    cur = tree.children[0];
    assert(cur != NULL && cur->child == 1 && "测试失败：第一个孩子应为 1");
    assert(cur->next != NULL && cur->next->child == 2 && "测试失败：第二个孩子应为 2");

    freeTreeList(&tree);

    printf("测试通过：树的列表表示法\n");
    return 0;
}
```
