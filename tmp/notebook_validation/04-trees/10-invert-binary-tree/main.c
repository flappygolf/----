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

struct TreeNode* buildSampleTree(void) {
    struct TreeNode* n1 = createNode(1);
    struct TreeNode* n2 = createNode(2);
    struct TreeNode* n3 = createNode(3);
    struct TreeNode* n4 = createNode(4);
    struct TreeNode* n5 = createNode(5);
    struct TreeNode* n6 = createNode(6);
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

struct TreeNode* invertTree(struct TreeNode* root) {
    // 提示：先处理空树，再交换当前结点的左右指针。
    // 交换后递归翻转两个子树即可。

    // ========== START ==========

    struct TreeNode* temp;
    if (root == NULL) {
        return NULL;
    }
    root->left = invertTree(root->left);
    root->right = invertTree(root->right);
    temp = root->left;
    root->left = root->right;
    root->right = temp;
    return root;


    // ==========  END  ==========
}

int main(void) {
    struct TreeNode* root = buildSampleTree();

    printf("开始评测：翻转二叉树\n");

    root = invertTree(root);

    assert(root->left != NULL && root->left->value == 3 && "测试失败：翻转后左孩子应为 3");
    assert(root->right != NULL && root->right->value == 2 && "测试失败：翻转后右孩子应为 2");
    assert(root->left->left != NULL && root->left->left->value == 6 && "测试失败：结点 3 的左孩子应为 6");
    assert(root->right->left != NULL && root->right->left->value == 5 && "测试失败：结点 2 的左孩子应为 5");
    assert(root->right->right != NULL && root->right->right->value == 4 && "测试失败：结点 2 的右孩子应为 4");
    assert(invertTree(NULL) == NULL && "测试失败：空树翻转后应仍为空");

    freeTree(root);

    printf("测试通过：翻转二叉树\n");
    return 0;
}


