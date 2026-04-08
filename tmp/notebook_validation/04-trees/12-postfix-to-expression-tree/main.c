#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define EXPR_STACK_CAPACITY 64

struct ExprNode {
    char value;
    struct ExprNode* left;
    struct ExprNode* right;
};

struct ExprNode* createExprNode(char value) {
    struct ExprNode* node = (struct ExprNode*)malloc(sizeof(struct ExprNode));
    assert(node != NULL && "内存分配失败：createExprNode");
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int isOperatorChar(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

int evalExprTree(const struct ExprNode* root) {
    int leftValue;
    int rightValue;
    if (root->left == NULL && root->right == NULL) {
        return root->value - '0';
    }
    leftValue = evalExprTree(root->left);
    rightValue = evalExprTree(root->right);
    if (root->value == '+') return leftValue + rightValue;
    if (root->value == '-') return leftValue - rightValue;
    if (root->value == '*') return leftValue * rightValue;
    return leftValue / rightValue;
}

void freeExprTree(struct ExprNode* root) {
    if (root == NULL) {
        return;
    }
    freeExprTree(root->left);
    freeExprTree(root->right);
    free(root);
}

struct ExprNode* buildExpressionTree(const char* postfix) {
    // 提示：数字结点直接入栈，运算符结点要从栈里取两个子树。
    // 注意先弹出的是右子树，后弹出的是左子树。

    // ========== START ==========

    struct ExprNode* stack[EXPR_STACK_CAPACITY];
    int top = -1;
    int i = 0;

    while (postfix[i] != '\0') {
        char ch = postfix[i];
        if (ch >= '0' && ch <= '9') {
            top++;
            stack[top] = createExprNode(ch);
        } else if (isOperatorChar(ch)) {
            struct ExprNode* right = stack[top];
            struct ExprNode* left;
            struct ExprNode* node;
            top--;
            left = stack[top];
            top--;
            node = createExprNode(ch);
            node->left = left;
            node->right = right;
            top++;
            stack[top] = node;
        }
        i++;
    }

    if (top == 0) {
        return stack[0];
    }
    return NULL;


    // ==========  END  ==========
}

int main(void) {
    struct ExprNode* root1;
    struct ExprNode* root2;

    printf("开始评测：后缀表达式构造表达式树\n");

    root1 = buildExpressionTree("23+4*");
    assert(root1 != NULL && root1->value == '*' && "测试失败：23+4* 的根应为 *");
    assert(evalExprTree(root1) == 20 && "测试失败：(2+3)*4 的值应为 20");
    freeExprTree(root1);

    root2 = buildExpressionTree("82/3-");
    assert(root2 != NULL && root2->value == '-' && "测试失败：82/3- 的根应为 -");
    assert(evalExprTree(root2) == 1 && "测试失败：8/2-3 的值应为 1");
    freeExprTree(root2);

    printf("测试通过：后缀表达式构造表达式树\n");
    return 0;
}


