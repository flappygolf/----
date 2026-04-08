# BST 进阶查询：第 K 小元素

**[Markdown Cell: 题目与图解]**

* **题目：** 在 BST 中寻找第 K 小元素
* **目标：** 实现 `kthSmallest`，若 `k` 合法则返回第 `k` 小值，否则返回 `-1`。
* **图解思路：**

```text
BST 的中序遍历结果天然有序：
2, 3, 4, 5, 6, 7, 8

所以：
第 1 小 -> 第 1 个被中序访问的结点
第 4 小 -> 第 4 个被中序访问的结点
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
int kthSmallest(struct BSTNode* root, int k) {
    // 提示：利用中序遍历“从小到大”的性质。
    // 可以用显式栈模拟中序过程，并在访问第 k 个结点时返回。

    // ========== START ==========

    return -1;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct BSTNode* root = buildSampleBST();

    printf("开始评测：BST 第 K 小元素\n");

    assert(kthSmallest(root, 1) == 2 && "测试失败：第 1 小应为 2");
    assert(kthSmallest(root, 3) == 4 && "测试失败：第 3 小应为 4");
    assert(kthSmallest(root, 4) == 5 && "测试失败：第 4 小应为 5");
    assert(kthSmallest(root, 7) == 8 && "测试失败：第 7 小应为 8");
    assert(kthSmallest(root, 0) == -1 && "测试失败：非法 k 应返回 -1");
    assert(kthSmallest(root, 9) == -1 && "测试失败：超范围 k 应返回 -1");

    freeBST(root);

    printf("测试通过：BST 第 K 小元素\n");
    return 0;
}
```
