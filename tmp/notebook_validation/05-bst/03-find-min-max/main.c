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

void findMinMax(struct BSTNode* root, struct BSTNode** minNode, struct BSTNode** maxNode) {
    // 提示：分别准备两个游标，一个向左走，一个向右走。
    // 空树时，两个输出参数都应写成 NULL。

    // ========== START ==========

    struct BSTNode* minCur;
    struct BSTNode* maxCur;

    if (root == NULL) {
        *minNode = NULL;
        *maxNode = NULL;
        return;
    }

    minCur = root;
    while (minCur->left != NULL) {
        minCur = minCur->left;
    }

    maxCur = root;
    while (maxCur->right != NULL) {
        maxCur = maxCur->right;
    }

    *minNode = minCur;
    *maxNode = maxCur;


    // ==========  END  ==========
}

int main(void) {
    struct BSTNode* root = buildSampleBST();
    struct BSTNode* minNode = NULL;
    struct BSTNode* maxNode = NULL;

    printf("开始评测：BST 最值查找\n");

    findMinMax(root, &minNode, &maxNode);
    assert(minNode != NULL && minNode->value == 2 && "测试失败：最小结点应为 2");
    assert(maxNode != NULL && maxNode->value == 8 && "测试失败：最大结点应为 8");

    findMinMax(root->left, &minNode, &maxNode);
    assert(minNode != NULL && minNode->value == 2 && "测试失败：左子树最小结点应为 2");
    assert(maxNode != NULL && maxNode->value == 4 && "测试失败：左子树最大结点应为 4");

    findMinMax(NULL, &minNode, &maxNode);
    assert(minNode == NULL && maxNode == NULL && "测试失败：空树应返回 NULL/NULL");

    freeBST(root);

    printf("测试通过：BST 最值查找\n");
    return 0;
}


