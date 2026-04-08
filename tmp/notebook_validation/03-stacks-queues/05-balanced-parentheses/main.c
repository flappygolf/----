#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define CHAR_STACK_CAPACITY 128

int isLeftBracket(char ch) {
    return ch == '(' || ch == '[' || ch == '{';
}

int isMatchingPair(char left, char right) {
    return (left == '(' && right == ')') ||
           (left == '[' && right == ']') ||
           (left == '{' && right == '}');
}

int isBalanced(const char* text) {
    // 提示：用字符栈保存尚未匹配的左括号。
    // 每遇到一个右括号，都要与当前栈顶配对检查。

    // ========== START ==========

    char stack[CHAR_STACK_CAPACITY];
    int top = -1;
    int i = 0;

    if (text == NULL) {
        return 1;
    }

    while (text[i] != '\0') {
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


    // ==========  END  ==========
}

int main(void) {
    printf("开始评测：符号平衡检测\n");

    assert(isBalanced("()") == 1 && "测试失败：简单圆括号应判定为平衡");
    assert(isBalanced("{[()()]}") == 1 && "测试失败：多种括号嵌套应判定为平衡");
    assert(isBalanced("(((())))") == 1 && "测试失败：连续嵌套应判定为平衡");
    assert(isBalanced("(]") == 0 && "测试失败：不同类型括号不能配对");
    assert(isBalanced("([)]") == 0 && "测试失败：交叉配对不合法");
    assert(isBalanced("(()") == 0 && "测试失败：左括号残留时应判定为不平衡");
    assert(isBalanced("())") == 0 && "测试失败：右括号多出时应判定为不平衡");
    assert(isBalanced("") == 1 && "测试失败：空字符串可视为平衡");

    printf("测试通过：符号平衡检测\n");
    return 0;
}


