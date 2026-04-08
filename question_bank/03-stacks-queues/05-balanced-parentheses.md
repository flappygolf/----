# 栈进阶应用：符号平衡检测

**[Markdown Cell: 题目与图解]**

* **题目：** 检查括号字符串是否平衡
* **目标：** 实现 `isBalanced`，当字符串中的 `()[]{}` 全部合法配对时返回 `1`，否则返回 `0`。
* **图解思路：**

```text
输入：{ [ ( ) ] }

扫描到左括号：入栈
扫描到右括号：检查栈顶是否为对应左括号，然后出栈

若出现：
1. 右括号到来时栈为空
2. 栈顶类型不匹配
3. 扫描结束后栈不为空
则说明不平衡
```

**[Code Cell 1: 基础设施 (只读区)]**

```c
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
```

**[Code Cell 2: 玩家填空区]**

```c
int isBalanced(const char* text) {
    // 提示：用字符栈保存尚未匹配的左括号。
    // 每遇到一个右括号，都要与当前栈顶配对检查。

    // ========== START ==========

    return 0;

    // ==========  END  ==========
}
```

**[Code Cell 3: 严苛评测区]**

```c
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
```
