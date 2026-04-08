from __future__ import annotations

import json
import re
from pathlib import Path
from textwrap import dedent


ROOT = Path(__file__).resolve().parents[1]
SOURCE_ROOT = ROOT / "question_bank"
TARGET_ROOT = ROOT / "question_bank_ipynb"

NOTEBOOK_METADATA = {
    "kernelspec": {
        "display_name": "C++17 (xeus-cling)",
        "language": "C++",
        "name": "xcpp17",
    },
    "language_info": {
        "codemirror_mode": "text/x-c++src",
        "file_extension": ".cpp",
        "mimetype": "text/x-c++src",
        "name": "C++",
        "pygments_lexer": "c++",
    },
}

EXERCISE_PATTERN = re.compile(
    r"(?s)^# (?P<title>.+?)\n+"
    r"\*\*\[Markdown Cell:[^\]]+\]\*\*\s*\n\n(?P<markdown>.*?)\n\n"
    r"\*\*\[Code Cell 1:[^\]]+\]\*\*\s*\n\n```c\n(?P<code1>.*?)\n```\n\n"
    r"\*\*\[Code Cell 2:[^\]]+\]\*\*\s*\n\n```c\n(?P<code2>.*?)\n```\n\n"
    r"\*\*\[Code Cell 3:[^\]]+\]\*\*\s*\n\n```c\n(?P<code3>.*?)\n```[\n]*$"
)

ANSWER_SLOT_PATTERN = re.compile(
    r"(?s)(// ========== START ==========\n)(.*?)(\n\s*// ==========  END  ==========)"
)


def slot(text: str) -> str:
    cleaned = dedent(text).strip("\n")
    lines = cleaned.splitlines()
    return "\n".join(("    " + line) if line else "" for line in lines) + "\n"


SOLUTIONS = {
    "01-search/01-standard-binary-search.md": slot(
        """
        if (arr == NULL || size <= 0) {
            return -1;
        }
        {
            int left = 0;
            int right = size - 1;
            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (arr[mid] == target) {
                    return mid;
                }
                if (arr[mid] < target) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
        }
        return -1;
        """
    ),
    "01-search/02-first-equal.md": slot(
        """
        if (arr == NULL || size <= 0) {
            return -1;
        }
        {
            int left = 0;
            int right = size - 1;
            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (arr[mid] < target) {
                    left = mid + 1;
                } else if (arr[mid] > target) {
                    right = mid - 1;
                } else {
                    if (mid == 0 || arr[mid - 1] != target) {
                        return mid;
                    }
                    right = mid - 1;
                }
            }
        }
        return -1;
        """
    ),
    "01-search/03-last-equal.md": slot(
        """
        if (arr == NULL || size <= 0) {
            return -1;
        }
        {
            int left = 0;
            int right = size - 1;
            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (arr[mid] < target) {
                    left = mid + 1;
                } else if (arr[mid] > target) {
                    right = mid - 1;
                } else {
                    if (mid == size - 1 || arr[mid + 1] != target) {
                        return mid;
                    }
                    left = mid + 1;
                }
            }
        }
        return -1;
        """
    ),
    "01-search/04-first-ge.md": slot(
        """
        if (arr == NULL || size <= 0) {
            return size;
        }
        {
            int left = 0;
            int right = size - 1;
            int answer = size;
            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (arr[mid] >= target) {
                    answer = mid;
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }
            return answer;
        }
        """
    ),
    "02-linked-lists/01-singly-linked-list-basics.md": slot(
        """
        if (dummy == NULL) {
            return 0;
        }
        {
            struct Node* prev = dummy;
            while (prev->next != NULL) {
                if (prev->next->value == target) {
                    struct Node* toDelete = prev->next;
                    prev->next = toDelete->next;
                    free(toDelete);
                    return 1;
                }
                prev = prev->next;
            }
        }
        return 0;
        """
    ),
    "02-linked-lists/02-doubly-circular-list-basics.md": slot(
        """
        if (sentinel == NULL || node == NULL || node == sentinel) {
            return;
        }
        node->prev->next = node->next;
        node->next->prev = node->prev;
        free(node);
        """
    ),
    "02-linked-lists/03-reverse-linked-list.md": slot(
        """
        struct Node* prev = NULL;
        struct Node* cur = head;
        while (cur != NULL) {
            struct Node* next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        return prev;
        """
    ),
    "02-linked-lists/04-middle-node.md": slot(
        """
        struct Node* slow = head;
        struct Node* fast = head;
        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
        """
    ),
    "02-linked-lists/05-cycle-detection.md": slot(
        """
        struct Node* slow = head;
        struct Node* fast = head;
        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {
                return 1;
            }
        }
        return 0;
        """
    ),
    "02-linked-lists/06-merge-two-sorted-lists.md": slot(
        """
        struct Node dummy;
        struct Node* tail = &dummy;
        dummy.next = NULL;

        while (l1 != NULL && l2 != NULL) {
            if (l1->value <= l2->value) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }

        if (l1 != NULL) {
            tail->next = l1;
        } else {
            tail->next = l2;
        }

        return dummy.next;
        """
    ),
    "02-linked-lists/07-cursor-linked-list.md": slot(
        """
        int index;
        if (list->freeHead == NIL) {
            return NIL;
        }

        index = list->freeHead;
        list->freeHead = list->nodes[index].next;
        list->nodes[index].value = value;
        list->nodes[index].next = list->head;
        list->head = index;

        return index;
        """
    ),
    "03-stacks-queues/01-array-stack.md": slot(
        """
        if (stack->top + 1 >= STACK_CAPACITY) {
            return 0;
        }
        stack->top++;
        stack->data[stack->top] = value;
        return 1;
        """
    ),
    "03-stacks-queues/02-linked-stack.md": slot(
        """
        struct Node* node;
        if (stack->top == NULL) {
            return 0;
        }
        node = stack->top;
        *out = node->value;
        stack->top = node->next;
        free(node);
        return 1;
        """
    ),
    "03-stacks-queues/03-array-queue.md": slot(
        """
        if (queue->size >= ARRAY_QUEUE_CAPACITY) {
            return 0;
        }
        queue->data[queue->size] = value;
        queue->size++;
        return 1;
        """
    ),
    "03-stacks-queues/04-linked-queue.md": slot(
        """
        struct Node* node;
        if (queue->front == NULL) {
            return 0;
        }
        node = queue->front;
        *out = node->value;
        queue->front = node->next;
        if (queue->front == NULL) {
            queue->rear = NULL;
        }
        free(node);
        return 1;
        """
    ),
    "03-stacks-queues/05-balanced-parentheses.md": slot(
        """
        char stack[CHAR_STACK_CAPACITY];
        int top = -1;
        int i = 0;

        if (text == NULL) {
            return 1;
        }

        while (text[i] != '\\0') {
            char ch = text[i];
            if (isLeftBracket(ch)) {
                if (top + 1 >= CHAR_STACK_CAPACITY) {
                    return 0;
                }
                top++;
                stack[top] = ch;
            } else if (ch == ')' || ch == ']' || ch == '}') {
                if (top < 0) {
                    return 0;
                }
                if (!isMatchingPair(stack[top], ch)) {
                    return 0;
                }
                top--;
            }
            i++;
        }

        return top == -1;
        """
    ),
    "03-stacks-queues/06-infix-to-postfix.md": slot(
        """
        char stack[OP_STACK_CAPACITY];
        int top = -1;
        int outLen = 0;
        int i = 0;

        while (infix[i] != '\\0') {
            char ch = infix[i];

            if (ch == ' ') {
                i++;
                continue;
            }

            if (isDigitChar(ch)) {
                if (outLen + 1 >= capacity) {
                    return -1;
                }
                output[outLen] = ch;
                outLen++;
            } else if (ch == '(') {
                if (top + 1 >= OP_STACK_CAPACITY) {
                    return -1;
                }
                top++;
                stack[top] = ch;
            } else if (ch == ')') {
                while (top >= 0 && stack[top] != '(') {
                    if (outLen + 1 >= capacity) {
                        return -1;
                    }
                    output[outLen] = stack[top];
                    outLen++;
                    top--;
                }
                if (top < 0 || stack[top] != '(') {
                    return -1;
                }
                top--;
            } else if (isOperatorChar(ch)) {
                while (top >= 0 && isOperatorChar(stack[top]) &&
                       precedence(stack[top]) >= precedence(ch)) {
                    if (outLen + 1 >= capacity) {
                        return -1;
                    }
                    output[outLen] = stack[top];
                    outLen++;
                    top--;
                }
                if (top + 1 >= OP_STACK_CAPACITY) {
                    return -1;
                }
                top++;
                stack[top] = ch;
            } else {
                return -1;
            }

            i++;
        }

        while (top >= 0) {
            if (stack[top] == '(' || stack[top] == ')') {
                return -1;
            }
            if (outLen + 1 >= capacity) {
                return -1;
            }
            output[outLen] = stack[top];
            outLen++;
            top--;
        }

        if (outLen >= capacity) {
            return -1;
        }
        output[outLen] = '\\0';
        return outLen;
        """
    ),
    "03-stacks-queues/07-postfix-evaluation.md": slot(
        """
        int stack[INT_STACK_CAPACITY];
        int top = -1;
        int i = 0;

        while (expr[i] != '\\0') {
            char ch = expr[i];
            if (isDigitChar(ch)) {
                top++;
                stack[top] = ch - '0';
            } else {
                int right;
                int left;
                int value;
                right = stack[top];
                top--;
                left = stack[top];
                top--;

                if (ch == '+') {
                    value = left + right;
                } else if (ch == '-') {
                    value = left - right;
                } else if (ch == '*') {
                    value = left * right;
                } else {
                    value = left / right;
                }

                top++;
                stack[top] = value;
            }
            i++;
        }

        return stack[top];
        """
    ),
    "03-stacks-queues/08-min-stack.md": slot(
        """
        if (stack->top + 1 >= MIN_STACK_CAPACITY) {
            return 0;
        }

        stack->top++;
        stack->data[stack->top] = value;

        if (stack->top == 0 || value < stack->mins[stack->top - 1]) {
            stack->mins[stack->top] = value;
        } else {
            stack->mins[stack->top] = stack->mins[stack->top - 1];
        }

        return 1;
        """
    ),
    "03-stacks-queues/09-monotonic-stack.md": slot(
        """
        int stack[128];
        int top = -1;
        int i;

        for (i = 0; i < size; ++i) {
            result[i] = -1;
        }

        for (i = 0; i < size; ++i) {
            while (top >= 0 && arr[i] > arr[stack[top]]) {
                result[stack[top]] = arr[i];
                top--;
            }
            top++;
            stack[top] = i;
        }
        """
    ),
    "03-stacks-queues/10-circular-queue.md": slot(
        """
        if (queue->size >= CIRCULAR_QUEUE_CAPACITY) {
            return 0;
        }
        queue->data[queue->rear] = value;
        queue->rear = (queue->rear + 1) % CIRCULAR_QUEUE_CAPACITY;
        queue->size++;
        return 1;
        """
    ),
    "03-stacks-queues/11-queue-using-two-stacks.md": slot(
        """
        int value;

        if (stackIsEmpty(&queue->out)) {
            while (stackPop(&queue->in, &value)) {
                if (!stackPush(&queue->out, value)) {
                    return 0;
                }
            }
        }

        return stackPop(&queue->out, out);
        """
    ),
    "03-stacks-queues/12-stack-using-two-queues.md": slot(
        """
        int moved;
        struct Queue temp;

        if (stack->active.size == 0) {
            return 0;
        }

        while (stack->active.size > 1) {
            dequeueQueue(&stack->active, &moved);
            enqueueQueue(&stack->buffer, moved);
        }

        dequeueQueue(&stack->active, out);

        temp = stack->active;
        stack->active = stack->buffer;
        stack->buffer = temp;

        return 1;
        """
    ),
    "04-trees/01-tree-list-representation.md": slot(
        """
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
        """
    ),
    "04-trees/02-child-sibling-representation.md": slot(
        """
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
        """
    ),
    "04-trees/03-preorder-recursive.md": slot(
        """
        if (root == NULL) {
            return;
        }
        out[*size] = root->value;
        (*size)++;
        preorder(root->left, out, size);
        preorder(root->right, out, size);
        """
    ),
    "04-trees/04-postorder-recursive.md": slot(
        """
        if (root == NULL) {
            return;
        }
        postorder(root->left, out, size);
        postorder(root->right, out, size);
        out[*size] = root->value;
        (*size)++;
        """
    ),
    "04-trees/05-inorder-recursive.md": slot(
        """
        if (root == NULL) {
            return;
        }
        inorderRecursive(root->left, out, size);
        out[*size] = root->value;
        (*size)++;
        inorderRecursive(root->right, out, size);
        """
    ),
    "04-trees/06-inorder-iterative.md": slot(
        """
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
        """
    ),
    "04-trees/07-level-order-traversal.md": slot(
        """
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
        """
    ),
    "04-trees/08-max-depth.md": slot(
        """
        int leftDepth;
        int rightDepth;
        if (root == NULL) {
            return 0;
        }
        leftDepth = maxDepth(root->left);
        rightDepth = maxDepth(root->right);
        return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
        """
    ),
    "04-trees/09-min-depth.md": slot(
        """
        int leftDepth;
        int rightDepth;
        if (root == NULL) {
            return 0;
        }
        if (root->left == NULL && root->right == NULL) {
            return 1;
        }
        if (root->left == NULL) {
            return minDepth(root->right) + 1;
        }
        if (root->right == NULL) {
            return minDepth(root->left) + 1;
        }
        leftDepth = minDepth(root->left);
        rightDepth = minDepth(root->right);
        return (leftDepth < rightDepth ? leftDepth : rightDepth) + 1;
        """
    ),
    "04-trees/10-invert-binary-tree.md": slot(
        """
        struct TreeNode* temp;
        if (root == NULL) {
            return NULL;
        }
        root->left = invertTree(root->left);
        root->right = invertTree(root->right);
        temp = root->left;
        root->left = root->right;
        root->right = temp;
        return root;
        """
    ),
    "04-trees/11-lowest-common-ancestor.md": slot(
        """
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
        """
    ),
    "04-trees/12-postfix-to-expression-tree.md": slot(
        """
        struct ExprNode* stack[EXPR_STACK_CAPACITY];
        int top = -1;
        int i = 0;

        while (postfix[i] != '\\0') {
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
        """
    ),
    "04-trees/13-threaded-binary-tree.md": slot(
        """
        if (root == NULL) {
            return;
        }

        buildInOrderThreads(root->left, prev);

        if (root->left == NULL) {
            root->leftTag = 1;
            root->left = *prev;
        }

        if (*prev != NULL && (*prev)->right == NULL) {
            (*prev)->rightTag = 1;
            (*prev)->right = root;
        }

        *prev = root;

        buildInOrderThreads(root->right, prev);
        """
    ),
    "05-bst/01-recursive-search.md": slot(
        """
        if (root == NULL) {
            return NULL;
        }
        if (target < root->value) {
            return searchBSTRecursive(root->left, target);
        }
        if (target > root->value) {
            return searchBSTRecursive(root->right, target);
        }
        return root;
        """
    ),
    "05-bst/02-iterative-search.md": slot(
        """
        struct BSTNode* cur = root;
        while (cur != NULL) {
            if (target < cur->value) {
                cur = cur->left;
            } else if (target > cur->value) {
                cur = cur->right;
            } else {
                return cur;
            }
        }
        return NULL;
        """
    ),
    "05-bst/03-find-min-max.md": slot(
        """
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
        """
    ),
    "05-bst/04-validate-bst.md": slot(
        """
        if (root == NULL) {
            return 1;
        }
        if (root->value <= lower || root->value >= upper) {
            return 0;
        }
        return isValidBST(root->left, lower, root->value) &&
               isValidBST(root->right, root->value, upper);
        """
    ),
    "05-bst/05-kth-smallest.md": slot(
        """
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
        """
    ),
    "05-bst/06-insert-node.md": slot(
        """
        if (root == NULL) {
            return createBSTNode(value);
        }
        if (value < root->value) {
            root->left = insertBST(root->left, value);
        } else if (value > root->value) {
            root->right = insertBST(root->right, value);
        }
        return root;
        """
    ),
    "05-bst/07-delete-node.md": slot(
        """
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
        """
    ),
    "05-bst/08-lazy-delete.md": slot(
        """
        while (root != NULL) {
            if (value < root->value) {
                root = root->left;
            } else if (value > root->value) {
                root = root->right;
            } else {
                if (root->deleted) {
                    return 0;
                }
                root->deleted = 1;
                return 1;
            }
        }
        return 0;
        """
    ),
}


def normalize_text(text: str) -> str:
    return text.replace("\r\n", "\n").strip("\n") + "\n"


def convert_markdown_links(text: str) -> str:
    def replace_link(match: re.Match[str]) -> str:
        label = match.group(1)
        target = match.group(2)
        if target.endswith(".md") and not target.startswith("../"):
            target = target[:-3] + ".ipynb"
        return f"[{label}]({target})"

    return re.sub(r"\[([^\]]+)\]\(([^)]+)\)", replace_link, text)


def force_assert_enabled(code: str) -> str:
    return code.replace(
        "#include <assert.h>",
        "#ifdef NDEBUG\n#undef NDEBUG\n#endif\n#include <assert.h>",
    )


def markdown_cell(source: str, locked: bool = False) -> dict:
    metadata = {}
    if locked:
        metadata = {"editable": False, "deletable": False}
    return {
        "cell_type": "markdown",
        "metadata": metadata,
        "source": source.splitlines(keepends=True),
    }


def code_cell(source: str, locked: bool = False) -> dict:
    metadata = {}
    if locked:
        metadata = {"editable": False, "deletable": False}
    return {
        "cell_type": "code",
        "execution_count": None,
        "metadata": metadata,
        "outputs": [],
        "source": source.splitlines(keepends=True),
    }


def inject_answer(code: str, solution_body: str) -> str:
    def replacement(match: re.Match[str]) -> str:
        return match.group(1) + "\n" + solution_body.rstrip("\n") + "\n" + match.group(3)

    updated = ANSWER_SLOT_PATTERN.sub(replacement, code, count=1)
    if updated == code:
        raise ValueError("未找到 START/END 区域，无法注入答案。")
    return updated


def build_exercise_cells(rel_key: str, text: str, answer: bool) -> list[dict]:
    match = EXERCISE_PATTERN.match(text)
    if match is None:
        raise ValueError(f"题目文件结构无法解析：{rel_key}")

    title = match.group("title").strip()
    markdown_source = convert_markdown_links(match.group("markdown").strip()) + "\n"
    code1 = match.group("code1").rstrip() + "\n"
    code2 = match.group("code2").rstrip() + "\n"
    code3 = match.group("code3").rstrip() + "\n"

    code1 = force_assert_enabled(code1)
    code3 = adapt_test_cell_for_xeus_cling(code3)

    if answer:
        if rel_key not in SOLUTIONS:
            raise KeyError(f"缺少答案映射：{rel_key}")
        code2 = inject_answer(code2, SOLUTIONS[rel_key])
        top_markdown = (
            f"# {title}\n\n"
            f"> 这是答案版，`Code Cell 2` 已填入参考实现。\n\n"
            f"{markdown_source}"
        )
    else:
        top_markdown = f"# {title}\n\n{markdown_source}"

    return [
        markdown_cell(top_markdown, locked=True),
        code_cell(code1, locked=True),
        code_cell(code2, locked=answer),
        code_cell(code3, locked=True),
    ]


def adapt_test_cell_for_xeus_cling(code3: str) -> str:
    code3 = code3.rstrip()
    if re.search(r"\bint\s+main\s*\(\s*void\s*\)\s*\{", code3):
        return code3 + "\n\nmain();\n"
    return code3 + "\n"


def build_doc_cells(text: str) -> list[dict]:
    return [markdown_cell(convert_markdown_links(text), locked=True)]


def write_notebook(path: Path, cells: list[dict]) -> None:
    notebook = {
        "cells": cells,
        "metadata": NOTEBOOK_METADATA,
        "nbformat": 4,
        "nbformat_minor": 5,
    }
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(notebook, ensure_ascii=False, indent=2), encoding="utf-8")


def main() -> None:
    source_files = sorted(SOURCE_ROOT.rglob("*.md"))
    generated_count = 0

    for source_path in source_files:
        relative_path = source_path.relative_to(SOURCE_ROOT)
        rel_key = relative_path.as_posix()
        text = normalize_text(source_path.read_text(encoding="utf-8"))
        is_exercise = EXERCISE_PATTERN.match(text) is not None

        student_target = TARGET_ROOT / "student" / relative_path.with_suffix(".ipynb")
        answer_target = TARGET_ROOT / "answer" / relative_path.with_suffix(".ipynb")

        if is_exercise:
            write_notebook(student_target, build_exercise_cells(rel_key, text, answer=False))
            write_notebook(answer_target, build_exercise_cells(rel_key, text, answer=True))
        else:
            cells = build_doc_cells(text)
            write_notebook(student_target, cells)
            write_notebook(answer_target, cells)

        generated_count += 2

    print(f"Generated {generated_count} notebooks under {TARGET_ROOT}")


if __name__ == "__main__":
    main()
