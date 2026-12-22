import ast
import re
import unittest
from pathlib import Path

import pokelib

ROOT = Path(__file__).resolve().parents[3]
BLOCK = re.compile(r"```python[^\n]*\n(.*?)```", re.S)


def pages():
    for language in ("en", "it", "fr", "es", "de", "ja", "zh", "pt"):
        yield from sorted((ROOT / "docs" / "md" / language / "porting" / "python").rglob("*.md"))


class PythonDocs(unittest.TestCase):
    def test_every_block_is_valid_python(self):
        for page in pages():
            for index, block in enumerate(BLOCK.findall(page.read_text(encoding="utf-8"))):
                with self.subTest(page=str(page.relative_to(ROOT)), block=index):
                    ast.parse(block)

    def test_every_pokelib_name_exists(self):
        for page in pages():
            for index, block in enumerate(BLOCK.findall(page.read_text(encoding="utf-8"))):
                for name in re.findall(r"\bpokelib\.([A-Za-z_][A-Za-z_0-9]*)", block):
                    with self.subTest(page=str(page.relative_to(ROOT)), block=index, name=name):
                        self.assertTrue(hasattr(pokelib, name), name)


if __name__ == "__main__":
    unittest.main()
