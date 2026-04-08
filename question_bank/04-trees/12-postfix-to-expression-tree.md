# 进阶概念：后缀表达式构造表达式树

**[Markdown Cell: 题目与图解]**

* **题目：** 使用栈将后缀表达式转换为表达式树
* **目标：** 实现 `buildExpressionTree`，输入仅包含单个数字和 `+ - * /` 运算符的后缀表达式，返回表达式树根结点。
* **图解思路：**

```text
后缀：23+4*

扫描到数字：创建叶子结点并入栈
扫描到运算符：
1. 弹出右子树
2. 再弹出左子树
3. 新建运算符结点作为根，再入栈

最终栈中唯一的结点就是表达式树根。
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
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
```

**[Code Cell 2: 玩家填空区]**

```c
struct ExprNode* buildExpressionTree(const char* postfix) {
    // 提示：数字结点直接入栈，运算符结点要从栈里取两个子树。
    // 注意先弹出的是右子树，后弹出的是左子树。

    // ========== START ==========

    return NULL;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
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
```
