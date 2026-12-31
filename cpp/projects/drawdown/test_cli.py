"""Black-box CLI regressions; uses only Python's standard library."""
import os
import pathlib
import subprocess
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[3]
BINARY = ROOT / "build/cpp/drawdown/drawdown"


class DrawdownCLI(unittest.TestCase):
    def test_arguments_rejected(self):
        for argument in ["100", "--unknown", "values.txt"]:
            with self.subTest(argument=argument):
                result = subprocess.run([str(BINARY), argument], input="1 2 3", text=True,
                                        capture_output=True, timeout=10)
                self.assertEqual(result.returncode, 2)
                self.assertEqual(result.stdout, "")
                self.assertIn("arguments are not accepted", result.stderr)

    def test_output_failure(self):
        with open(os.devnull, "rb") as sink:
            result = subprocess.run([str(BINARY)], input="1 2 3", text=True,
                                    stdout=sink, stderr=subprocess.PIPE, timeout=10)
        self.assertEqual(result.returncode, 2)
        self.assertIn("output write failed", result.stderr)

    def invoke(self, text):
        return subprocess.run(
            [str(BINARY)], input=text, text=True, capture_output=True, timeout=10
        )

    def test_valid_paths(self):
        for text, expected in [("100 80 120 60 130", 0.5), ("100\n200\t300", 0.0),
                               ("1e2 5e1", 0.5), ("100 " * 100000 + "50", 0.5)]:
            with self.subTest(text=text[:30]):
                result = self.invoke(text)
                self.assertEqual(result.returncode, 0)
                self.assertEqual(float(result.stdout), expected)
                self.assertEqual(result.stderr, "")

    def test_invalid_input_never_prints_a_partial_result(self):
        for text in ["", " \n", "100 bad", "100 12oops", "100 0", "100 -1",
                     "100 nan", "100 inf", "100 1e999"]:
            with self.subTest(text=text):
                result = self.invoke(text)
                self.assertEqual(result.returncode, 2)
                self.assertEqual(result.stdout, "")
                self.assertTrue(result.stderr.startswith("drawdown:"))


if __name__ == "__main__":
    unittest.main()
