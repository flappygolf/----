#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define TREE_LIST_MAX 10

struct ChildNode {
    int child;
    struct ChildNode* next;
};

struct TreeList {
    int vertexCount;
    struct ChildNode* children[TREE_LIST_MAX];
};

void initTreeList(struct TreeList* tree, int vertexCount) {
    int i;
    tree->vertexCount = vertexCount;
    for (i = 0; i < TREE_LIST_MAX; ++i) {
        tree->children[i] = NULL;
    }
}

int childCount(const struct TreeList* tree, int parent) {
    int count = 0;
    struct ChildNode* cur = tree->children[parent];
    while (cur != NULL) {
        ++count;
        cur = cur->next;
    }
    return count;
}

void freeTreeList(struct TreeList* tree) {
    int i;
    for (i = 0; i < tree->vertexCount; ++i) {
        struct ChildNode* cur = tree->children[i];
        while (cur != NULL) {
            struct ChildNode* next = cur->next;
            free(cur);
            cur = next;
        }
        tree->children[i] = NULL;
    }
}

int addChildEdge(struct TreeList* tree, int parent, int child) {
    // 提示：先校验 parent 和 child 是否在合法编号范围内。
    // 追加到链表末尾，能更直观地保持孩子加入顺序。

    // ========== START ==========

    struct ChildNode* node;
    struct ChildNode* cur;

    if (tree == NULL || parent < 0 || child < 0 ||
        parent >= tree->vertexCount || child >= tree->vertexCount) {
        return 0;
    }

    node = (struct ChildNode*)malloc(sizeof(struct ChildNode));
    assert(node != NULL && "内存分配失败：addChildEdge");
    node->child = child;
    node->next = NULL;

    if (tree->children[parent] == NULL) {
        tree->children[parent] = node;
        return 1;
    }

    cur = tree->children[parent];
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
    return 1;


    // ==========  END  ==========
}

int main(void) {
    struct TreeList tree;
    struct ChildNode* cur;

    initTreeList(&tree, 6);

    printf("开始评测：树的列表表示法\n");

    assert(addChildEdge(&tree, 0, 1) == 1 && "测试失败：0->1 应添加成功");
    assert(addChildEdge(&tree, 0, 2) == 1 && "测试失败：0->2 应添加成功");
    assert(addChildEdge(&tree, 1, 3) == 1 && "测试失败：1->3 应添加成功");
    assert(addChildEdge(&tree, 1, 4) == 1 && "测试失败：1->4 应添加成功");
    assert(addChildEdge(&tree, 2, 5) == 1 && "测试失败：2->5 应添加成功");
    assert(addChildEdge(&tree, 10, 1) == 0 && "测试失败：非法父结点应返回 0");

    assert(childCount(&tree, 0) == 2 && "测试失败：结点 0 应有 2 个孩子");
    assert(childCount(&tree, 1) == 2 && "测试失败：结点 1 应有 2 个孩子");
    assert(childCount(&tree, 2) == 1 && "测试失败：结点 2 应有 1 个孩子");

    cur = tree.children[0];
    assert(cur != NULL && cur->child == 1 && "测试失败：第一个孩子应为 1");
    assert(cur->next != NULL && cur->next->child == 2 && "测试失败：第二个孩子应为 2");

    freeTreeList(&tree);

    printf("测试通过：树的列表表示法\n");
    return 0;
}


