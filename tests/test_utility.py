"""Integer-root boundary checks independent of floating-point arithmetic."""
import random
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LIMIT = (1 << 63) - 1


def integer_root(a, n):
    if a <= 1 or n == 1:
        return a
    if n >= a.bit_length():
        return 1
    low, high = 0, a
    while low < high:
        middle = (low + high + 1) // 2
        if middle ** n <= a:
            low = middle
        else:
            high = middle - 1
    return low


class UtilityTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory(prefix="utility-test-")
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        source = (ROOT / "src/utility.cpp").read_bytes()
        extracted = subprocess.run(
            [sys.executable, str(ROOT / "scripts/libparser.py"), "-c2"],
            input=source, capture_output=True, check=True,
        ).stdout
        program = directory / "main.cpp"
        program.write_bytes(extracted)
        cls.executable = directory / "main"
        subprocess.run([
            "g++", "-std=c++20", "-O1", "-fsanitize=undefined,float-cast-overflow",
            "-fno-sanitize-recover=all", str(program), "-o", str(cls.executable),
        ], capture_output=True, check=True, timeout=120)

    def check_roots(self, queries):
        data = str(len(queries)) + "\n" + "".join(f"{a} {n}\n" for a, n in queries)
        result = subprocess.run(
            [str(self.executable)], input=data, capture_output=True, text=True, timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stderr, "")
        self.assertEqual(list(map(int, result.stdout.split())),
                         [integer_root(a, n) for a, n in queries])

    def test_small_exhaustive(self):
        self.check_roots([(a, n) for a in range(2001) for n in range(1, 16)])

    def test_perfect_powers_neighbors_and_limits(self):
        queries = {(a, n) for a in [0, 1, 2, LIMIT - 1, LIMIT]
                   for n in [1, 2, 3, 31, 32, 63, 64, LIMIT]}
        for n in range(2, 64):
            maximum = integer_root(LIMIT, n)
            for base in {1, 2, 3, 10, maximum - 1, maximum}:
                power = base ** n
                for a in [power - 1, power, power + 1]:
                    if 0 <= a <= LIMIT:
                        queries.add((a, n))
        self.check_roots(sorted(queries))

    def test_random_signed_64bit(self):
        rng = random.Random(20261203)
        self.check_roots([(rng.randrange(LIMIT + 1), rng.randrange(1, 65)) for _ in range(2000)])

    def test_official_case_filter_keeps_signed_boundaries(self):
        sys.path.insert(0, str(ROOT / "scripts"))
        from verify import restrict_integer_root_cases
        with tempfile.TemporaryDirectory() as directory:
            p = Path(directory)
            (p / "sample.in").write_text(f"4\n0 2\n{LIMIT} 1\n{LIMIT + 1} 1\n1 64\n")
            (p / "sample.out").write_text(f"0\n{LIMIT}\n{LIMIT + 1}\n1\n")
            (p / "unsigned.in").write_text(f"1\n{1 << 63} 2\n")
            (p / "unsigned.out").write_text("3037000499\n")
            restrict_integer_root_cases(p)
            self.assertEqual((p / "sample.in").read_text(), f"3\n0 2\n{LIMIT} 1\n1 64\n")
            self.assertEqual((p / "sample.out").read_text(), f"0\n{LIMIT}\n1\n")
            self.assertFalse((p / "unsigned.in").exists())
            self.assertFalse((p / "unsigned.out").exists())


if __name__ == "__main__":
    unittest.main()
