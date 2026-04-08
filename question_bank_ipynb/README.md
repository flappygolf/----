# Jupyter Notebook 题库说明

本目录是由 `question_bank/` 中的 Markdown 题库批量生成的 Jupyter Notebook 版本，适合直接在 `xeus-cling` 环境中打开使用。

## 目录

- `student/`：学生练习版，`Code Cell 2` 保留填空区。
- `answer/`：参考答案版，`Code Cell 2` 已自动填入答案。

## 入口文件

- `student/INDEX.ipynb`
- `answer/INDEX.ipynb`
- `student/INTRODUCTION.ipynb`
- `answer/INTRODUCTION.ipynb`

## 生成脚本

如需在修改题库后重新生成 Notebook，请运行：

```powershell
python tools/generate_question_bank_ipynb.py
```

## 验证脚本

如需重新检查答案版是否可编译、可运行，请执行：

```powershell
python tools/validate_answer_notebooks.py
```

详细验证结果会输出到：

```text
tmp/notebook_validation/validation_report.json
```
