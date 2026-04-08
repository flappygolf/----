# Notebook 验证报告

验证日期：2026-04-08

## 验证范围

- 目录：`question_bank_ipynb/answer/`
- 对象：全部答案版 Notebook
- 方式：提取每道题的 3 个代码单元，拼接成 C 源文件后，用 `gcc` 编译并执行

## 验证结果

- 总 Notebook 数：52
- 练习题通过数：44
- 说明类 Notebook 跳过数：8
- 失败数：0

## 使用的脚本

- 生成：`tools/generate_question_bank_ipynb.py`
- 验证：`tools/validate_answer_notebooks.py`

## 详细结果

详细 JSON 报告见：

```text
tmp/notebook_validation/validation_report.json
```
