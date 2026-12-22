import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parents[1] / "tools"))
from long_line import abcd, capacitor_mvar, solve

Z, Y = 0.08 + 0.4j, 2.8e-6j


class LongLine(unittest.TestCase):
    def test_reciprocal(self):
        a, b, c, d = abcd(Z, Y, 300)
        self.assertAlmostEqual(abs(a * d - b * c - 1), 0, places=9)

    def test_short_line_limit(self):
        a, b, _, _ = abcd(Z, Y, 1)
        self.assertAlmostEqual(abs(a), 1, places=5)
        self.assertAlmostEqual(abs(b - Z), 0, places=5)

    def test_better_pf_helps(self):
        low, high = solve(220, 100, 0.8, Z, Y, 300), solve(220, 100, 0.95, Z, Y, 300)
        self.assertGreater(high["efficiency"], low["efficiency"])
        self.assertLess(high["regulation"], low["regulation"])

    def test_capacitor(self):
        self.assertAlmostEqual(capacitor_mvar(100, 0.8, 1.0), 75, places=6)


if __name__ == "__main__":
    unittest.main()
