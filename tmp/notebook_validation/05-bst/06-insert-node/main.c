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

struct BSTNode* insertBST(struct BSTNode* root, int value) {
    // 提示：当递归走到空位置时，就应该新建结点。
    // 严格 BST 通常不插入重复值。

    // ========== START ==========

    if (root == NULL) {
        return createBSTNode(value);
    }
    if (value < root->value) {
        root->left = insertBST(root->left, value);
    } else if (value > root->value) {
        root->right = insertBST(root->right, value);
    }
    return root;


    // ==========  END  ==========
}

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


