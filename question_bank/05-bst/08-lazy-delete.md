# BST 增删改：惰性删除标记

**[Markdown Cell: 题目与图解]**

* **题目：** 为 BST 结点打上惰性删除标记
* **目标：** 实现 `lazyDelete`，找到目标值后仅把 `deleted` 标记置为 `1`，并返回 `1`；若未找到或已删除则返回 `0`。
* **图解思路：**

```text
普通删除：真的断链并释放结点
惰性删除：结构暂时不动，只做逻辑删除

        5
      /   \
     3*    7

其中 3* 表示：
value = 3
deleted = 1
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct LazyBSTNode {
    int value;
    int deleted;
    struct LazyBSTNode* left;
    struct LazyBSTNode* right;
};

struct LazyBSTNode* createLazyNode(int value) {
    struct LazyBSTNode* node = (struct LazyBSTNode*)malloc(sizeof(struct LazyBSTNode));
    assert(node != NULL && "内存分配失败：createLazyNode");
    node->value = value;
    node->deleted = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct LazyBSTNode* searchActive(struct LazyBSTNode* root, int value) {
    while (root != NULL) {
        if (value < root->value) {
            root = root->left;
        } else if (value > root->value) {
            root = root->right;
        } else {
            return root->deleted ? NULL : root;
        }
    }
    return NULL;
}

void freeLazyBST(struct LazyBSTNode* root) {
    if (root == NULL) {
        return;
    }
    freeLazyBST(root->left);
    freeLazyBST(root->right);
    free(root);
}
```

**[Code Cell 2: 玩家填空区]**

```c
int lazyDelete(struct LazyBSTNode* root, int value) {
    // 提示：查找过程仍然遵循 BST 的大小关系。
    // 找到目标结点后，不断链，只修改 deleted 标志。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct LazyBSTNode* root = createLazyNode(5);
    root->left = createLazyNode(3);
    root->right = createLazyNode(7);
    root->left->left = createLazyNode(2);
    root->left->right = createLazyNode(4);

    printf("开始评测：BST 惰性删除\n");

    assert(searchActive(root, 3) != NULL && "测试失败：删除前应能找到 3");
    assert(lazyDelete(root, 3) == 1 && "测试失败：第一次惰性删除 3 应成功");
    assert(root->left->deleted == 1 && "测试失败：结点 3 应被标记为已删除");
    assert(searchActive(root, 3) == NULL && "测试失败：逻辑查找时应忽略已删除结点");
    assert(lazyDelete(root, 3) == 0 && "测试失败：重复惰性删除同一结点应返回 0");
    assert(lazyDelete(root, 42) == 0 && "测试失败：不存在的结点应返回 0");

    freeLazyBST(root);

    printf("测试通过：BST 惰性删除\n");
    return 0;
}
```
