import os
import pathlib
import subprocess
import unittest

BINARY = pathlib.Path(__file__).resolve().parents[3] / "build/cpp/online_variance/variance"

class VarianceCLI(unittest.TestCase):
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

    def test_contract(self):
        for data, output in [("1 2 3 4 5", "sample 2.5\npopulation 2\n"),
                             ("-1\n1", "sample 2\npopulation 1\n"),
                             ("7 7", "sample 0\npopulation 0\n"),
                             ("", None), ("1", None), ("1 2oops", None),
                             ("1 nan", None), ("1 inf", None), ("1 1e101", None)]:
            with self.subTest(data=data):
                result = subprocess.run([str(BINARY)], input=data, text=True,
                                        capture_output=True, timeout=10)
                self.assertEqual(result.returncode, 0 if output is not None else 2)
                self.assertEqual(result.stdout, output or "")
                if output is None:
                    self.assertTrue(result.stderr.startswith("variance:"))
                else:
                    self.assertEqual(result.stderr, "")

if __name__ == "__main__":
    unittest.main()
