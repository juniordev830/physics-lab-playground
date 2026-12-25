import hashlib
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import zipfile

from tools.package_release import FILES, build


class PackageTests(unittest.TestCase):
    def test_source_package_is_reproducible_and_extractable(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            first, second = root / "first.zip", root / "second.zip"
            build(first)
            build(second)
            self.assertEqual(first.read_bytes(), second.read_bytes())
            original = first.read_bytes()
            with self.assertRaises(FileExistsError):
                build(first)
            self.assertEqual(first.read_bytes(), original)
            extracted = root / "source"
            with zipfile.ZipFile(first) as archive:
                self.assertIsNone(archive.testzip())
                self.assertEqual(set(archive.namelist()), set(FILES) | {"SHA256SUMS"})
                archive.extractall(extracted)
            for line in (extracted / "SHA256SUMS").read_text().splitlines():
                digest, path = line.split("  ", 1)
                self.assertEqual(hashlib.sha256((extracted / path).read_bytes()).hexdigest(), digest)
            # Run a fresh educational world suite; no recursion into packaging tests.
            subprocess.run(
                [sys.executable, "-m", "unittest", "discover", "-s", "tests", "-p", "test_world.py", "-q"],
                cwd=extracted, check=True, capture_output=True, timeout=10,
            )
