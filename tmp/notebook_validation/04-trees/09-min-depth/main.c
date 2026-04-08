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

int minDepth(struct TreeNode* root) {
    // 提示：如果某个孩子为空，不能直接拿 0 去做最小值比较。
    // 单孩子结点应沿着“非空的那一边”继续算深度。

    // ========== START ==========

    int leftDepth;
    int rightDepth;
    if (root == NULL) {
        return 0;
    }
    if (root->left == NULL && root->right == NULL) {
        return 1;
    }
    if (root->left == NULL) {
        return minDepth(root->right) + 1;
    }
    if (root->right == NULL) {
        return minDepth(root->left) + 1;
    }
    leftDepth = minDepth(root->left);
    rightDepth = minDepth(root->right);
    return (leftDepth < rightDepth ? leftDepth : rightDepth) + 1;


    // ==========  END  ==========
}

int main(void) {
    struct TreeNode* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->left->left = createNode(5);

    printf("开始评测：最小深度\n");

    assert(minDepth(root) == 2 && "测试失败：样例树最小深度应为 2");
    assert(minDepth(root->left) == 3 && "测试失败：左子树最小深度应为 3");
    assert(minDepth(root->right) == 1 && "测试失败：叶子结点最小深度应为 1");
    assert(minDepth(NULL) == 0 && "测试失败：空树最小深度应为 0");

    freeTree(root);

    printf("测试通过：最小深度\n");
    return 0;
}


