# BST 进阶查询：验证是否为严格 BST

**[Markdown Cell: 题目与图解]**

* **题目：** 验证一棵二叉树是否为严格的二叉搜索树
* **目标：** 实现 `isValidBST`，使用上下界约束判断整棵树是否合法；合法返回 `1`，否则返回 `0`。
* **图解思路：**

```text
对每个结点维护一个合法区间：

根结点：(-inf, +inf)
进入左子树：(lower, root->value)
进入右子树：(root->value, upper)

只比较“父子”还不够，
因为某个结点可能违反更高层祖先给出的边界。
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
int isValidBST(struct BSTNode* root, long long lower, long long upper) {
    // 提示：当前结点值必须严格落在 (lower, upper) 之间。
    // 左右子树的上界和下界要分别收紧。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct BSTNode* valid = createBSTNode(5);
    struct BSTNode* invalid = createBSTNode(5);

    valid->left = createBSTNode(3);
    valid->right = createBSTNode(7);
    valid->left->left = createBSTNode(2);
    valid->left->right = createBSTNode(4);
    valid->right->left = createBSTNode(6);
    valid->right->right = createBSTNode(8);

    invalid->left = createBSTNode(3);
    invalid->right = createBSTNode(7);
    invalid->left->left = createBSTNode(2);
    invalid->left->right = createBSTNode(6);

    printf("开始评测：验证 BST\n");

    assert(isValidBST(valid, -2147483649LL, 2147483648LL) == 1 && "测试失败：合法 BST 应返回 1");
    assert(isValidBST(invalid, -2147483649LL, 2147483648LL) == 0 && "测试失败：非法 BST 应返回 0");
    assert(isValidBST(NULL, -2147483649LL, 2147483648LL) == 1 && "测试失败：空树应视为合法 BST");

    freeBST(valid);
    freeBST(invalid);

    printf("测试通过：验证 BST\n");
    return 0;
}
```
