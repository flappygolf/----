# 进阶概念：中序线索二叉树

**[Markdown Cell: 题目与图解]**

* **题目：** 构建二叉树的中序线索
* **目标：** 实现 `buildInOrderThreads`，为所有空孩子指针补上中序前驱或后继线索。
* **图解思路：**

```text
中序序列：4, 2, 5, 1, 3

若某结点没有左孩子：
left 指向其中序前驱，leftTag = 1

若某结点没有右孩子：
right 指向其中序后继，rightTag = 1

这样在某些场景下，可不借助栈完成遍历跳转。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct ThreadNode {
    int value;
    struct ThreadNode* left;
    struct ThreadNode* right;
    int leftTag;
    int rightTag;
};

struct ThreadNode* createThreadNode(int value) {
    struct ThreadNode* node = (struct ThreadNode*)malloc(sizeof(struct ThreadNode));
    assert(node != NULL && "内存分配失败：createThreadNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    node->leftTag = 0;
    node->rightTag = 0;
    return node;
}

void freeThreadTree(struct ThreadNode* root) {
    if (root == NULL) {
        return;
    }
    if (root->leftTag == 0) {
        freeThreadTree(root->left);
    }
    if (root->rightTag == 0) {
        freeThreadTree(root->right);
    }
    free(root);
}
```

**[Code Cell 2: 玩家填空区]**

```c
void buildInOrderThreads(struct ThreadNode* root, struct ThreadNode** prev) {
    // 提示：递归顺序仍是中序“左-根-右”。
    // 当前结点没有左孩子时，left 可以线索化到前驱；前驱没有右孩子时，right 可以线索化到当前结点。

    // ========== START ==========


    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct ThreadNode* n1 = createThreadNode(1);
    struct ThreadNode* n2 = createThreadNode(2);
    struct ThreadNode* n3 = createThreadNode(3);
    struct ThreadNode* n4 = createThreadNode(4);
    struct ThreadNode* n5 = createThreadNode(5);
    struct ThreadNode* prev = NULL;

    n1->left = n2;
    n1->right = n3;
    n2->left = n4;
    n2->right = n5;

    printf("开始评测：中序线索二叉树\n");

    buildInOrderThreads(n1, &prev);
    if (prev != NULL && prev->right == NULL) {
        prev->rightTag = 1;
        prev->right = NULL;
    }

    assert(n4->leftTag == 1 && n4->left == NULL && "测试失败：4 没有左孩子，应线索到 NULL");
    assert(n4->rightTag == 1 && n4->right == n2 && "测试失败：4 的后继应为 2");
    assert(n5->leftTag == 1 && n5->left == n2 && "测试失败：5 的前驱应为 2");
    assert(n5->rightTag == 1 && n5->right == n1 && "测试失败：5 的后继应为 1");
    assert(n3->leftTag == 1 && n3->left == n1 && "测试失败：3 的前驱应为 1");
    assert(n3->rightTag == 1 && n3->right == NULL && "测试失败：中序最后一个结点 3 的后继应为 NULL");

    freeThreadTree(n1);

    printf("测试通过：中序线索二叉树\n");
    return 0;
}
```
