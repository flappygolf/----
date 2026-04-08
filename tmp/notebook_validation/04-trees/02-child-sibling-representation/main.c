#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct CSNode {
    char value;
    struct CSNode* firstChild;
    struct CSNode* nextSibling;
};

struct CSNode* createCSNode(char value) {
    struct CSNode* node = (struct CSNode*)malloc(sizeof(struct CSNode));
    assert(node != NULL && "内存分配失败：createCSNode");
    node->value = value;
    node->firstChild = NULL;
    node->nextSibling = NULL;
    return node;
}

void freeCSTree(struct CSNode* root) {
    if (root == NULL) {
        return;
    }
    freeCSTree(root->firstChild);
    freeCSTree(root->nextSibling);
    free(root);
}

struct CSNode* addChild(struct CSNode* parent, char value) {
    // 提示：如果 parent 还没有孩子，新结点就是 firstChild。
    // 否则沿着 nextSibling 走到最右侧，再把新结点接上。

    // ========== START ==========

    struct CSNode* node;
    struct CSNode* cur;

    if (parent == NULL) {
        return NULL;
    }

    node = createCSNode(value);
    if (parent->firstChild == NULL) {
        parent->firstChild = node;
        return node;
    }

    cur = parent->firstChild;
    while (cur->nextSibling != NULL) {
        cur = cur->nextSibling;
    }
    cur->nextSibling = node;
    return node;


    // ==========  END  ==========
}

int main(void) {
    struct CSNode* root = createCSNode('A');
    struct CSNode* b;
    struct CSNode* c;
    struct CSNode* d;

    printf("开始评测：儿子-兄弟表示法\n");

    b = addChild(root, 'B');
    c = addChild(root, 'C');
    d = addChild(root, 'D');

    assert(root->firstChild == b && "测试失败：第一个孩子应为 B");
    assert(b->nextSibling == c && "测试失败：B 的兄弟应为 C");
    assert(c->nextSibling == d && "测试失败：C 的兄弟应为 D");
    assert(d->nextSibling == NULL && "测试失败：D 后面不应再有兄弟");

    addChild(b, 'E');
    addChild(b, 'F');
    assert(b->firstChild != NULL && b->firstChild->value == 'E' && "测试失败：B 的第一个孩子应为 E");
    assert(b->firstChild->nextSibling != NULL && b->firstChild->nextSibling->value == 'F' && "测试失败：B 的第二个孩子应为 F");

    freeCSTree(root);

    printf("测试通过：儿子-兄弟表示法\n");
    return 0;
}


