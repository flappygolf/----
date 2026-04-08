from __future__ import annotations

import json
import shutil
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
ANSWER_ROOT = ROOT / "question_bank_ipynb" / "answer"
BUILD_ROOT = ROOT / "tmp" / "notebook_validation"
REPORT_PATH = BUILD_ROOT / "validation_report.json"


def load_notebook(path: Path) -> dict:
    return json.loads(path.read_text(encoding="utf-8"))


def notebook_to_c_source(path: Path) -> str | None:
    data = load_notebook(path)
    cells = data.get("cells", [])
    if len(cells) != 4:
        return None

    code_cells = [cell for cell in cells if cell.get("cell_type") == "code"]
    if len(code_cells) != 3:
        return None

    source_parts = []
    for cell in code_cells:
        source_parts.append(sanitize_notebook_code("".join(cell.get("source", []))))
        source_parts.append("\n\n")
    return "".join(source_parts)


def sanitize_notebook_code(source: str) -> str:
    lines = source.splitlines()
    while lines and lines[-1].strip() == "":
        lines.pop()
    if lines and lines[-1].strip() == "main();":
        lines.pop()
    return "\n".join(lines)


def run_command(command: list[str], cwd: Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        command,
        cwd=str(cwd),
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        shell=False,
    )


def validate_notebook(notebook_path: Path) -> dict:
    relative = notebook_path.relative_to(ANSWER_ROOT)
    source = notebook_to_c_source(notebook_path)
    result = {
        "notebook": relative.as_posix(),
        "status": "skipped",
        "compile_returncode": None,
        "run_returncode": None,
        "stdout": "",
        "stderr": "",
    }

    if source is None:
        return result

    workdir = BUILD_ROOT / relative.with_suffix("")
    workdir.mkdir(parents=True, exist_ok=True)
    source_path = workdir / "main.c"
    exe_path = workdir / "main.exe"
    source_path.write_text(source, encoding="utf-8")

    compile_cmd = [
        "gcc",
        "-std=c11",
        "-Wall",
        "-Wextra",
        "-pedantic",
        "-finput-charset=UTF-8",
        str(source_path),
        "-o",
        str(exe_path),
    ]
    compiled = run_command(compile_cmd, workdir)
    result["compile_returncode"] = compiled.returncode
    result["stderr"] = compiled.stderr
    result["stdout"] = compiled.stdout

    if compiled.returncode != 0:
        result["status"] = "compile_failed"
        return result

    executed = run_command([str(exe_path)], workdir)
    result["run_returncode"] = executed.returncode
    result["stdout"] = executed.stdout
    result["stderr"] = executed.stderr

    if executed.returncode != 0:
        result["status"] = "run_failed"
    else:
        result["status"] = "passed"

    return result


def main() -> int:
    if not ANSWER_ROOT.exists():
        print(f"未找到答案版目录：{ANSWER_ROOT}", file=sys.stderr)
        return 1

    if BUILD_ROOT.exists():
        shutil.rmtree(BUILD_ROOT)
    BUILD_ROOT.mkdir(parents=True, exist_ok=True)

    results = []
    notebooks = sorted(ANSWER_ROOT.rglob("*.ipynb"))
    for notebook in notebooks:
        results.append(validate_notebook(notebook))

    REPORT_PATH.write_text(
        json.dumps(results, ensure_ascii=False, indent=2),
        encoding="utf-8",
    )

    passed = sum(1 for item in results if item["status"] == "passed")
    skipped = sum(1 for item in results if item["status"] == "skipped")
    failed = len(results) - passed - skipped

    print(f"Total: {len(results)}")
    print(f"Passed: {passed}")
    print(f"Skipped: {skipped}")
    print(f"Failed: {failed}")

    if failed:
        print("Failed notebooks:")
        for item in results:
            if item["status"] not in {"passed", "skipped"}:
                print(f"- {item['status']}: {item['notebook']}")
        return 1

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
