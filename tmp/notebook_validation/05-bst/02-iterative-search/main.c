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

struct BSTNode* searchBSTIterative(struct BSTNode* root, int target) {
    // 提示：用一个游标指针 cur 从根往下走。
    // 每次比较后只可能继续进入一边子树。

    // ========== START ==========

    struct BSTNode* cur = root;
    while (cur != NULL) {
        if (target < cur->value) {
            cur = cur->left;
        } else if (target > cur->value) {
            cur = cur->right;
        } else {
            return cur;
        }
    }
    return NULL;


    // ==========  END  ==========
}

int main(void) {
    struct BSTNode* root = buildSampleBST();
    struct BSTNode* found;

    printf("开始评测：BST 迭代查找\n");

    found = searchBSTIterative(root, 2);
    assert(found != NULL && found->value == 2 && "测试失败：应找到结点 2");

    found = searchBSTIterative(root, 8);
    assert(found != NULL && found->value == 8 && "测试失败：应找到结点 8");

    found = searchBSTIterative(root, 10);
    assert(found == NULL && "测试失败：不存在的值应返回 NULL");

    found = searchBSTIterative(NULL, 10);
    assert(found == NULL && "测试失败：空树查找应返回 NULL");

    freeBST(root);

    printf("测试通过：BST 迭代查找\n");
    return 0;
}


