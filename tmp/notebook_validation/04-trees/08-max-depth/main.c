#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct TreeNode {
    int value;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* createNode(int value) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    assert(node != NULL && "内存分配失败：createNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void freeTree(struct TreeNode* root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int maxDepth(struct TreeNode* root) {
    // 提示：空树深度为 0。
    // 非空时，答案等于左右子树较大深度再加 1。

    // ========== START ==========

    int leftDepth;
    int rightDepth;
    if (root == NULL) {
        return 0;
    }
    leftDepth = maxDepth(root->left);
    rightDepth = maxDepth(root->right);
    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;


    // ==========  END  ==========
}

int main(void) {
    struct TreeNode* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);

    printf("开始评测：最大深度\n");

    assert(maxDepth(root) == 3 && "测试失败：样例树最大深度应为 3");
    assert(maxDepth(root->right) == 1 && "测试失败：单结点子树深度应为 1");
    assert(maxDepth(NULL) == 0 && "测试失败：空树深度应为 0");

    freeTree(root);

    printf("测试通过：最大深度\n");
    return 0;
}


