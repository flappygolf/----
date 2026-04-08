# 二叉树遍历：层序遍历

**[Markdown Cell: 题目与图解]**

* **题目：** 使用队列实现二叉树层序遍历
* **目标：** 按从上到下、从左到右的顺序把结点值写入数组 `out`，并通过 `size` 返回写入个数。
* **图解思路：**

```text
队列初始放入根结点

每次循环：
1. 队头出队并访问
2. 若它有左孩子，入队
3. 若它有右孩子，入队

因此访问顺序天然就是按层展开。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TREE_QUEUE_CAPACITY 32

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
void levelOrder(struct TreeNode* root, int* out, int* size) {
    // 提示：用数组模拟一个简单队列即可。
    // 根结点先入队，然后循环“出一个、进两个候选孩子”。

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
    int expected[] = {1, 2, 3, 4, 5, 6};

    printf("开始评测：层序遍历\n");

    levelOrder(root, out, &size);
    assert(size == 6 && "测试失败：遍历结点数应为 6");
    assertArrayEquals(out, expected, 6);

    freeTree(root);

    printf("测试通过：层序遍历\n");
    return 0;
}
```
