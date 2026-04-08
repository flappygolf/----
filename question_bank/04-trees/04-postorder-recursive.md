# 二叉树遍历：后序递归遍历

**[Markdown Cell: 题目与图解]**

* **题目：** 实现二叉树后序遍历
* **目标：** 按“左-右-根”顺序把结点值写入数组 `out`，并通过 `size` 返回写入个数。
* **图解思路：**

```text
        1
      /   \
     2     3
    / \     \
   4   5     6

后序：4, 5, 2, 6, 3, 1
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
void postorder(struct TreeNode* root, int* out, int* size) {
    // 提示：顺序是“先左，再右，最后根”。
    // 递归版本的关键是把访问语句放到两个子树之后。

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
    int expected[] = {4, 5, 2, 6, 3, 1};

    printf("开始评测：后序递归遍历\n");

    postorder(root, out, &size);
    assert(size == 6 && "测试失败：遍历结点数应为 6");
    assertArrayEquals(out, expected, 6);

    freeTree(root);

    printf("测试通过：后序递归遍历\n");
    return 0;
}
```
