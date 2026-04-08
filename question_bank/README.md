# 数据结构 C 语言 Jupyter 题库

本题库严格依据根目录 [readme.md](../readme.md) 中的教学大纲整理，面向 `xeus-cling` C/C++ 内核下的 **纯 C 语言** 练习场景。每一道题都采用统一的“四段式 Notebook Cell 模板”组织，方便直接复制到 Jupyter Notebook 中使用。

## 设计目标

1. 题目范围严格对齐教学大纲，不扩展到竞赛型超纲内容。
2. 每道题都包含图解、挖空代码和严苛评测，适合教学、自练和助教批改。
3. 题库按知识点拆分为独立文件，避免全部挤在一个大文件中，后续便于扩容。
4. 所有测试区都强调 `malloc/free` 配对与 `assert` 断言，强化内存管理习惯。

## 目录结构

```text
question_bank/
├─ README.md
├─ INDEX.md
├─ 01-search/
├─ 02-linked-lists/
├─ 03-stacks-queues/
├─ 04-trees/
└─ 05-bst/
```

## 使用方式

1. 按知识点进入对应专题目录。
2. 打开单题 Markdown 文件。
3. 按文件中的顺序，将 Markdown Cell 和 3 个 Code Cell 复制到 Jupyter Notebook。
4. 保留 Code Cell 1 与 Code Cell 3，仅在 Code Cell 2 的 `START/END` 区域填空。
5. 运行评测区并确认所有断言通过，且内存释放完整。

## 编写约定

- 所有题目默认使用 UTF-8 编码。
- 代码示例坚持纯 C 风格，使用 `stdio.h`、`stdlib.h`、`assert.h` 等标准头文件。
- 需要布尔语义时，显式引入 `stdbool.h`。
- 所有题目都尽量为“单知识点主问 + 必要边界条件评测”的形式，便于组卷。

## 导航入口

完整专题索引见 [INDEX.md](./INDEX.md)。
面向使用者的介绍文件见 [INTRODUCTION.md](./INTRODUCTION.md)。
