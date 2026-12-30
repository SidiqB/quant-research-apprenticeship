import math
import os
import pathlib
import subprocess
import unittest

BINARY = pathlib.Path(__file__).resolve().parents[3] / "build/cpp/compound_returns/compound-return"

class CompoundReturnCLI(unittest.TestCase):
    def test_valid_inputs(self):
        for data, expected in [("", 0), ("0.25 -0.2", 0),
                               ("0.1\n0.1", 0.21), ("-1 0.5", -1),
                               ("1e-18", 1e-18), ("10", 10)]:
            with self.subTest(data=data):
                result = subprocess.run([str(BINARY)], input=data, text=True,
                                        capture_output=True, timeout=10)
                self.assertEqual(result.returncode, 0)
                self.assertEqual(result.stderr, "")
                self.assertEqual(len(result.stdout.splitlines()), 1)
                self.assertTrue(math.isclose(float(result.stdout), expected,
                                            rel_tol=1e-14, abs_tol=1e-30))

    def test_invalid_inputs_have_no_result(self):
        for data in ["0.1oops", "0.1,0.2", "nan", "inf", "-1.01", "10.01",
                     "-1 nan", "-1 bad", "1e999", " ".join(["10"] * 1000)]:
            with self.subTest(data=data[:40]):
                result = subprocess.run([str(BINARY)], input=data, text=True,
                                        capture_output=True, timeout=10)
                self.assertEqual(result.returncode, 2)
                self.assertEqual(result.stdout, "")
                self.assertTrue(result.stderr.startswith("compound-return:"))

    def test_arguments_rejected(self):
        for argument in ["0.1", "--unknown", "returns.txt"]:
            with self.subTest(argument=argument):
                result = subprocess.run([str(BINARY), argument], input="0.2", text=True,
                                        capture_output=True, timeout=10)
                self.assertEqual(result.returncode, 2)
                self.assertEqual(result.stdout, "")
                self.assertIn("arguments are not accepted", result.stderr)

    def test_output_failure(self):
        with open(os.devnull, "rb") as sink:
            result = subprocess.run([str(BINARY)], input="0.1", text=True,
                                    stdout=sink, stderr=subprocess.PIPE, timeout=10)
        self.assertEqual(result.returncode, 2)
        self.assertIn("output write failed", result.stderr)

if __name__ == "__main__":
    unittest.main()
