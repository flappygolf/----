#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TREE_STACK_CAPACITY 32

struct TreeNode {
    int value;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* createTreeNode(int value) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    assert(node != NULL && "内存分配失败：createTreeNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct TreeNode* buildSampleTree(void) {
    struct TreeNode* n1 = createTreeNode(1);
    struct TreeNode* n2 = createTreeNode(2);
    struct TreeNode* n3 = createTreeNode(3);
    struct TreeNode* n4 = createTreeNode(4);
    struct TreeNode* n5 = createTreeNode(5);
    struct TreeNode* n6 = createTreeNode(6);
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

void assertArrayEquals(const int* actual, const int* expected, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        assert(actual[i] == expected[i] && "测试失败：遍历结果不正确");
    }
}

void inorderIterative(struct TreeNode* root, int* out, int* size) {
    // 提示：准备一个显式栈保存沿途结点。
    // while 条件通常是“当前结点非空 或 栈非空”。

    // ========== START ==========

    struct TreeNode* stack[TREE_STACK_CAPACITY];
    struct TreeNode* cur = root;
    int top = -1;

    while (cur != NULL || top >= 0) {
        while (cur != NULL) {
            top++;
            stack[top] = cur;
            cur = cur->left;
        }

        cur = stack[top];
        top--;
        out[*size] = cur->value;
        (*size)++;
        cur = cur->right;
    }


    // ==========  END  ==========
}

int main(void) {
    struct TreeNode* root = buildSampleTree();
    int out[16];
    int size = 0;
    int expected[] = {4, 2, 5, 1, 3, 6};

    printf("开始评测：中序非递归遍历\n");

    inorderIterative(root, out, &size);
    assert(size == 6 && "测试失败：遍历结点数应为 6");
    assertArrayEquals(out, expected, 6);

    freeTree(root);

    printf("测试通过：中序非递归遍历\n");
    return 0;
}


