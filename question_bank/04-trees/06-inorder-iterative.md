# 二叉树遍历：中序非递归遍历

**[Markdown Cell: 题目与图解]**

* **题目：** 使用栈实现二叉树中序遍历
* **目标：** 不使用递归，按“左-根-右”顺序把结点值写入数组 `out`，并通过 `size` 返回写入个数。
* **图解思路：**

```text
核心套路：
1. 一路向左，把沿途结点压栈
2. 到空后，弹出栈顶并访问
3. 转向被访问结点的右子树，再重复

栈模拟了递归调用链。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TREE_STACK_CAPACITY 32

struct TreeNode {
    int value;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* createTreeNode(int value) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    assert(node != NULL && "内存分配失败：createTreeNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct TreeNode* buildSampleTree(void) {
    struct TreeNode* n1 = createTreeNode(1);
    struct TreeNode* n2 = createTreeNode(2);
    struct TreeNode* n3 = createTreeNode(3);
    struct TreeNode* n4 = createTreeNode(4);
    struct TreeNode* n5 = createTreeNode(5);
    struct TreeNode* n6 = createTreeNode(6);
    n1->left = n2;
    n1->right = n3;
    n2->left = n4;
    n2->right = n5;
    n3->right = n6;
    return n1;
}

void freeTree(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void assertArrayEquals(const int* actual, const int* expected, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        assert(actual[i] == expected[i] && "测试失败：遍历结果不正确");
    }
}
```

**[Code Cell 2: 玩家填空区]**

```c
void inorderIterative(struct TreeNode* root, int* out, int* size) {
    // 提示：准备一个显式栈保存沿途结点。
    // while 条件通常是“当前结点非空 或 栈非空”。

    // ========== START ==========


    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct TreeNode* root = buildSampleTree();
    int out[16];
    int size = 0;
    int expected[] = {4, 2, 5, 1, 3, 6};

    printf("开始评测：中序非递归遍历\n");

    inorderIterative(root, out, &size);
    assert(size == 6 && "测试失败：遍历结点数应为 6");
    assertArrayEquals(out, expected, 6);

    freeTree(root);

    printf("测试通过：中序非递归遍历\n");
    return 0;
}
```
