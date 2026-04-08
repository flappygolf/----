# 经典计算：二叉树最小深度

**[Markdown Cell: 题目与图解]**

* **题目：** 计算二叉树最小深度
* **目标：** 实现 `minDepth`，返回从根结点到最近叶子结点的结点数。
* **图解思路：**

```text
        1
      /   \
     2     3
    /
   4
  /
 5

注意：
不能把空子树直接当作深度 0 后参与 min 比较，
否则会错误地把结点 1 的最小深度算成 1。

真正最近叶子是 3，所以最小深度是 2。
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
int minDepth(struct TreeNode* root) {
    // 提示：如果某个孩子为空，不能直接拿 0 去做最小值比较。
    // 单孩子结点应沿着“非空的那一边”继续算深度。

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
    root->left->left->left = createNode(5);

    printf("开始评测：最小深度\n");

    assert(minDepth(root) == 2 && "测试失败：样例树最小深度应为 2");
    assert(minDepth(root->left) == 3 && "测试失败：左子树最小深度应为 3");
    assert(minDepth(root->right) == 1 && "测试失败：叶子结点最小深度应为 1");
    assert(minDepth(NULL) == 0 && "测试失败：空树最小深度应为 0");

    freeTree(root);

    printf("测试通过：最小深度\n");
    return 0;
}
```
