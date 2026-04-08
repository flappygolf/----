# BST 基础操作：递归查找

**[Markdown Cell: 题目与图解]**

* **题目：** 在二叉搜索树中递归查找目标值
* **目标：** 实现 `searchBSTRecursive`，找到则返回对应结点指针，否则返回 `NULL`。
* **图解思路：**

```text
        5
      /   \
     3     7
    / \   / \
   2   4 6   8

若 target < 5，去左子树
若 target > 5，去右子树
若 target == 5，当前结点就是答案
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct BSTNode {
    int value;
    struct BSTNode* left;
    struct BSTNode* right;
};

struct BSTNode* createBSTNode(int value) {
    struct BSTNode* node = (struct BSTNode*)malloc(sizeof(struct BSTNode));
    assert(node != NULL && "内存分配失败：createBSTNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct BSTNode* buildSampleBST(void) {
    struct BSTNode* n5 = createBSTNode(5);
    struct BSTNode* n3 = createBSTNode(3);
    struct BSTNode* n7 = createBSTNode(7);
    struct BSTNode* n2 = createBSTNode(2);
    struct BSTNode* n4 = createBSTNode(4);
    struct BSTNode* n6 = createBSTNode(6);
    struct BSTNode* n8 = createBSTNode(8);
    n5->left = n3;
    n5->right = n7;
    n3->left = n2;
    n3->right = n4;
    n7->left = n6;
    n7->right = n8;
    return n5;
}

void freeBST(struct BSTNode* root) {
    if (root == NULL) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}
```

**[Code Cell 2: 玩家填空区]**

```c
struct BSTNode* searchBSTRecursive(struct BSTNode* root, int target) {
    // 提示：利用 BST 的大小关系剪枝。
    // 每次递归只会进入一个方向的子树。

    // ========== START ==========

    return NULL;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct BSTNode* root = buildSampleBST();
    struct BSTNode* found;

    printf("开始评测：BST 递归查找\n");

    found = searchBSTRecursive(root, 6);
    assert(found != NULL && found->value == 6 && "测试失败：应找到结点 6");

    found = searchBSTRecursive(root, 5);
    assert(found == root && "测试失败：应找到根结点 5");

    found = searchBSTRecursive(root, 9);
    assert(found == NULL && "测试失败：不存在的值应返回 NULL");

    found = searchBSTRecursive(NULL, 3);
    assert(found == NULL && "测试失败：空树查找应返回 NULL");

    freeBST(root);

    printf("测试通过：BST 递归查找\n");
    return 0;
}
```
