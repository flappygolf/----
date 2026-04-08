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

void inorderCollect(struct BSTNode* root, int* out, int* size) {
    if (root == NULL) {
        return;
    }
    inorderCollect(root->left, out, size);
    out[*size] = root->value;
    (*size)++;
    inorderCollect(root->right, out, size);
}

void freeBST(struct BSTNode* root) {
    if (root == NULL) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

void assertArrayEquals(const int* actual, const int* expected, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        assert(actual[i] == expected[i] && "测试失败：删除后的中序结果不正确");
    }
}

struct BSTNode* deleteBSTNode(struct BSTNode* root, int value) {
    // 提示：先按 BST 查找目标结点。
    // 若度为 2，按题意用“右子树最小结点”替换当前值，再递归删除那个替代结点。

    // ========== START ==========

    if (root == NULL) {
        return NULL;
    }

    if (value < root->value) {
        root->left = deleteBSTNode(root->left, value);
    } else if (value > root->value) {
        root->right = deleteBSTNode(root->right, value);
    } else {
        if (root->left == NULL) {
            struct BSTNode* rightChild = root->right;
            free(root);
            return rightChild;
        }
        if (root->right == NULL) {
            struct BSTNode* leftChild = root->left;
            free(root);
            return leftChild;
        }
        {
            struct BSTNode* successor = root->right;
            while (successor->left != NULL) {
                successor = successor->left;
            }
            root->value = successor->value;
            root->right = deleteBSTNode(root->right, successor->value);
        }
    }

    return root;


    // ==========  END  ==========
}

int main(void) {
    struct BSTNode* root = buildSampleBST();
    int out[16];
    int size = 0;
    int expected[] = {2, 3, 4, 6, 7, 8};

    printf("开始评测：BST 删除结点\n");

    root = deleteBSTNode(root, 5);
    assert(root != NULL && root->value == 6 && "测试失败：按右子树最小结点替换后，新根应为 6");

    inorderCollect(root, out, &size);
    assert(size == 6 && "测试失败：删除一个结点后应剩 6 个结点");
    assertArrayEquals(out, expected, 6);

    root = deleteBSTNode(root, 2);
    assert(root->left->left == NULL && "测试失败：删除叶子结点 2 后，该位置应为空");

    root = deleteBSTNode(root, 42);
    assert(root != NULL && root->value == 6 && "测试失败：删除不存在元素不应破坏树");

    freeBST(root);

    printf("测试通过：BST 删除结点\n");
    return 0;
}


