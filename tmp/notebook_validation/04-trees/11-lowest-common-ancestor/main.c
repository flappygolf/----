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

struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {
    // 提示：递归返回“当前子树里找到的目标结点或祖先”。
    // 如果左右递归都非空，说明 p 和 q 分布在两边，当前结点就是答案。

    // ========== START ==========

    struct TreeNode* leftResult;
    struct TreeNode* rightResult;

    if (root == NULL || root == p || root == q) {
        return root;
    }

    leftResult = lowestCommonAncestor(root->left, p, q);
    rightResult = lowestCommonAncestor(root->right, p, q);

    if (leftResult != NULL && rightResult != NULL) {
        return root;
    }

    if (leftResult != NULL) {
        return leftResult;
    }
    return rightResult;


    // ==========  END  ==========
}

int main(void) {
    struct TreeNode* n3 = createNode(3);
    struct TreeNode* n5 = createNode(5);
    struct TreeNode* n1 = createNode(1);
    struct TreeNode* n6 = createNode(6);
    struct TreeNode* n2 = createNode(2);
    struct TreeNode* n0 = createNode(0);
    struct TreeNode* n8 = createNode(8);
    struct TreeNode* n7 = createNode(7);
    struct TreeNode* n4 = createNode(4);
    struct TreeNode* ans;

    n3->left = n5;
    n3->right = n1;
    n5->left = n6;
    n5->right = n2;
    n1->left = n0;
    n1->right = n8;
    n2->left = n7;
    n2->right = n4;

    printf("开始评测：最近公共祖先\n");

    ans = lowestCommonAncestor(n3, n6, n4);
    assert(ans == n5 && "测试失败：LCA(6,4) 应为 5");

    ans = lowestCommonAncestor(n3, n5, n1);
    assert(ans == n3 && "测试失败：LCA(5,1) 应为 3");

    ans = lowestCommonAncestor(n3, n7, n8);
    assert(ans == n3 && "测试失败：LCA(7,8) 应为 3");

    ans = lowestCommonAncestor(n3, n5, n4);
    assert(ans == n5 && "测试失败：LCA(5,4) 应为 5");

    freeTree(n3);

    printf("测试通过：最近公共祖先\n");
    return 0;
}


