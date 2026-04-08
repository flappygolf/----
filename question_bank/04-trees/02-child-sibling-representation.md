# 树的表示：儿子-兄弟表示法添加孩子

**[Markdown Cell: 题目与图解]**

* **题目：** 在儿子-兄弟表示法中为结点添加孩子
* **目标：** 实现 `addChild`，把新结点追加到 `parent` 的孩子序列末尾，并返回新结点指针。
* **图解思路：**

```text
A
|
B -> C -> D

在儿子-兄弟表示法中：
1. parent->firstChild 指向第一个孩子
2. 同层兄弟通过 nextSibling 串起来

这使“一棵多叉树”可以转成“二叉链式风格”的存储。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct CSNode {
    char value;
    struct CSNode* firstChild;
    struct CSNode* nextSibling;
};

struct CSNode* createCSNode(char value) {
    struct CSNode* node = (struct CSNode*)malloc(sizeof(struct CSNode));
    assert(node != NULL && "内存分配失败：createCSNode");
    node->value = value;
    node->firstChild = NULL;
    node->nextSibling = NULL;
    return node;
}

void freeCSTree(struct CSNode* root) {
    if (root == NULL) {
        return;
    }
    freeCSTree(root->firstChild);
    freeCSTree(root->nextSibling);
    free(root);
}
```

**[Code Cell 2: 玩家填空区]**

```c
struct CSNode* addChild(struct CSNode* parent, char value) {
    // 提示：如果 parent 还没有孩子，新结点就是 firstChild。
    // 否则沿着 nextSibling 走到最右侧，再把新结点接上。

    // ========== START ==========

    return NULL;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct CSNode* root = createCSNode('A');
    struct CSNode* b;
    struct CSNode* c;
    struct CSNode* d;

    printf("开始评测：儿子-兄弟表示法\n");

    b = addChild(root, 'B');
    c = addChild(root, 'C');
    d = addChild(root, 'D');

    assert(root->firstChild == b && "测试失败：第一个孩子应为 B");
    assert(b->nextSibling == c && "测试失败：B 的兄弟应为 C");
    assert(c->nextSibling == d && "测试失败：C 的兄弟应为 D");
    assert(d->nextSibling == NULL && "测试失败：D 后面不应再有兄弟");

    addChild(b, 'E');
    addChild(b, 'F');
    assert(b->firstChild != NULL && b->firstChild->value == 'E' && "测试失败：B 的第一个孩子应为 E");
    assert(b->firstChild->nextSibling != NULL && b->firstChild->nextSibling->value == 'F' && "测试失败：B 的第二个孩子应为 F");

    freeCSTree(root);

    printf("测试通过：儿子-兄弟表示法\n");
    return 0;
}
```
