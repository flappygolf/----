#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TREE_QUEUE_CAPACITY 32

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

void levelOrder(struct TreeNode* root, int* out, int* size) {
    // 提示：用数组模拟一个简单队列即可。
    // 根结点先入队，然后循环“出一个、进两个候选孩子”。

    // ========== START ==========

    struct TreeNode* queue[TREE_QUEUE_CAPACITY];
    int front = 0;
    int rear = 0;

    if (root == NULL) {
        return;
    }

    queue[rear] = root;
    rear++;

    while (front < rear) {
        struct TreeNode* node = queue[front];
        front++;

        out[*size] = node->value;
        (*size)++;

        if (node->left != NULL) {
            queue[rear] = node->left;
            rear++;
        }
        if (node->right != NULL) {
            queue[rear] = node->right;
            rear++;
        }
    }


    // ==========  END  ==========
}

int main(void) {
    struct TreeNode* root = buildSampleTree();
    int out[16];
    int size = 0;
    int expected[] = {1, 2, 3, 4, 5, 6};

    printf("开始评测：层序遍历\n");

    levelOrder(root, out, &size);
    assert(size == 6 && "测试失败：遍历结点数应为 6");
    assertArrayEquals(out, expected, 6);

    freeTree(root);

    printf("测试通过：层序遍历\n");
    return 0;
}


