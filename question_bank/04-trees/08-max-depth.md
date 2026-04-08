# 经典计算：二叉树最大深度

**[Markdown Cell: 题目与图解]**

* **题目：** 计算二叉树最大深度
* **目标：** 实现 `maxDepth`，返回从根结点到最深叶子结点的结点数。
* **图解思路：**

```text
        1
      /   \
     2     3
    /
   4

左子树深度 = 2
右子树深度 = 1

整棵树深度 = max(2, 1) + 1 = 3
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct TreeNode {
    int value;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* createNode(int value) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    assert(node != NULL && "内存分配失败：createNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void freeTree(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
```

**[Code Cell 2: 玩家填空区]**

```c
int maxDepth(struct TreeNode* root) {
    // 提示：空树深度为 0。
    // 非空时，答案等于左右子树较大深度再加 1。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct TreeNode* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);

    printf("开始评测：最大深度\n");

    assert(maxDepth(root) == 3 && "测试失败：样例树最大深度应为 3");
    assert(maxDepth(root->right) == 1 && "测试失败：单结点子树深度应为 1");
    assert(maxDepth(NULL) == 0 && "测试失败：空树深度应为 0");

    freeTree(root);

    printf("测试通过：最大深度\n");
    return 0;
}
```
