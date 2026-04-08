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

int isValidBST(struct BSTNode* root, long long lower, long long upper) {
    // 提示：当前结点值必须严格落在 (lower, upper) 之间。
    // 左右子树的上界和下界要分别收紧。

    // ========== START ==========

    if (root == NULL) {
        return 1;
    }
    if (root->value <= lower || root->value >= upper) {
        return 0;
    }
    return isValidBST(root->left, lower, root->value) &&
           isValidBST(root->right, root->value, upper);


    // ==========  END  ==========
}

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


