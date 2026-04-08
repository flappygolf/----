#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct LazyBSTNode {
    int value;
    int deleted;
    struct LazyBSTNode* left;
    struct LazyBSTNode* right;
};

struct LazyBSTNode* createLazyNode(int value) {
    struct LazyBSTNode* node = (struct LazyBSTNode*)malloc(sizeof(struct LazyBSTNode));
    assert(node != NULL && "内存分配失败：createLazyNode");
    node->value = value;
    node->deleted = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct LazyBSTNode* searchActive(struct LazyBSTNode* root, int value) {
    while (root != NULL) {
        if (value < root->value) {
            root = root->left;
        } else if (value > root->value) {
            root = root->right;
        } else {
            return root->deleted ? NULL : root;
        }
    }
    return NULL;
}

void freeLazyBST(struct LazyBSTNode* root) {
    if (root == NULL) {
        return;
    }
    freeLazyBST(root->left);
    freeLazyBST(root->right);
    free(root);
}

int lazyDelete(struct LazyBSTNode* root, int value) {
    // 提示：查找过程仍然遵循 BST 的大小关系。
    // 找到目标结点后，不断链，只修改 deleted 标志。

    // ========== START ==========

    while (root != NULL) {
        if (value < root->value) {
            root = root->left;
        } else if (value > root->value) {
            root = root->right;
        } else {
            if (root->deleted) {
                return 0;
            }
            root->deleted = 1;
            return 1;
        }
    }
    return 0;


    // ==========  END  ==========
}

int main(void) {
    struct LazyBSTNode* root = createLazyNode(5);
    root->left = createLazyNode(3);
    root->right = createLazyNode(7);
    root->left->left = createLazyNode(2);
    root->left->right = createLazyNode(4);

    printf("开始评测：BST 惰性删除\n");

    assert(searchActive(root, 3) != NULL && "测试失败：删除前应能找到 3");
    assert(lazyDelete(root, 3) == 1 && "测试失败：第一次惰性删除 3 应成功");
    assert(root->left->deleted == 1 && "测试失败：结点 3 应被标记为已删除");
    assert(searchActive(root, 3) == NULL && "测试失败：逻辑查找时应忽略已删除结点");
    assert(lazyDelete(root, 3) == 0 && "测试失败：重复惰性删除同一结点应返回 0");
    assert(lazyDelete(root, 42) == 0 && "测试失败：不存在的结点应返回 0");

    freeLazyBST(root);

    printf("测试通过：BST 惰性删除\n");
    return 0;
}


