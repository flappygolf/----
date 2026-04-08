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

int kthSmallest(struct BSTNode* root, int k) {
    // 提示：利用中序遍历“从小到大”的性质。
    // 可以用显式栈模拟中序过程，并在访问第 k 个结点时返回。

    // ========== START ==========

    struct BSTNode* stack[64];
    struct BSTNode* cur = root;
    int top = -1;
    int count = 0;

    if (k <= 0) {
        return -1;
    }

    while (cur != NULL || top >= 0) {
        while (cur != NULL) {
            top++;
            stack[top] = cur;
            cur = cur->left;
        }

        cur = stack[top];
        top--;
        count++;
        if (count == k) {
            return cur->value;
        }
        cur = cur->right;
    }

    return -1;


    // ==========  END  ==========
}

int main(void) {
    struct BSTNode* root = buildSampleBST();

    printf("开始评测：BST 第 K 小元素\n");

    assert(kthSmallest(root, 1) == 2 && "测试失败：第 1 小应为 2");
    assert(kthSmallest(root, 3) == 4 && "测试失败：第 3 小应为 4");
    assert(kthSmallest(root, 4) == 5 && "测试失败：第 4 小应为 5");
    assert(kthSmallest(root, 7) == 8 && "测试失败：第 7 小应为 8");
    assert(kthSmallest(root, 0) == -1 && "测试失败：非法 k 应返回 -1");
    assert(kthSmallest(root, 9) == -1 && "测试失败：超范围 k 应返回 -1");

    freeBST(root);

    printf("测试通过：BST 第 K 小元素\n");
    return 0;
}


