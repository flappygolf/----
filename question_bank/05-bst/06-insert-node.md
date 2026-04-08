# BST 增删改：插入结点

**[Markdown Cell: 题目与图解]**

* **题目：** 向严格 BST 中插入新结点
* **目标：** 实现 `insertBST`，若值不存在则插入并返回根结点；若值已存在，保持原树不变。
* **图解思路：**

```text
插入 6：
        5
      /   \
     3     7

6 > 5，进入右子树
6 < 7，进入左子树
7 的左孩子为空，在这里挂上新结点 6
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

void inorderCollect(struct BSTNode* root, int* out, int* size) {
    if (root == NULL) {
        return;
    }
    inorderCollect(root->left, out, size);
    out[*size] = root->value;
    (*size)++;
    inorderCollect(root->right, out, size);
}

void freeBST(struct BSTNode* root) {
    if (root == NULL) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

void assertArrayEquals(const int* actual, const int* expected, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        assert(actual[i] == expected[i] && "测试失败：BST 中序结果不正确");
    }
}
```

**[Code Cell 2: 玩家填空区]**

```c
struct BSTNode* insertBST(struct BSTNode* root, int value) {
    // 提示：当递归走到空位置时，就应该新建结点。
    // 严格 BST 通常不插入重复值。

    // ========== START ==========

    return NULL;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
int main(void) {
    struct BSTNode* root = NULL;
    int out[16];
    int size = 0;
    int expected[] = {2, 3, 4, 5, 6, 7};

    printf("开始评测：BST 插入结点\n");

    root = insertBST(root, 5);
    root = insertBST(root, 3);
    root = insertBST(root, 7);
    root = insertBST(root, 2);
    root = insertBST(root, 4);
    root = insertBST(root, 6);
    root = insertBST(root, 7);

    inorderCollect(root, out, &size);
    assert(size == 6 && "测试失败：重复插入 7 后，结点数应仍为 6");
    assertArrayEquals(out, expected, 6);

    freeBST(root);

    printf("测试通过：BST 插入结点\n");
    return 0;
}
```
