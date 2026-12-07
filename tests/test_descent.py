import json
import unittest
from pathlib import Path

from scripts.descent import certificate

ROOT = Path(__file__).resolve().parents[1]


def ordinary(n):
    return 3 * n + 1 if n % 2 else n // 2


def checked_prefix(start, depth):
    n = start
    for _ in range(depth):
        was_odd = n % 2
        n = ordinary(n)
        if was_odd:
            n = ordinary(n)
        yield n


class FirstDescentTests(unittest.TestCase):
    def test_depth_two(self):
        self.assertEqual(certificate(2)["whole_surviving_classes"], [3])
        self.assertEqual(certificate(2)["partial_surviving_classes"], [])

    def test_depth_twelve_artifact(self):
        path = ROOT / "results" / "descent-depth-12.json"
        self.assertEqual(certificate(12), json.loads(path.read_text()))

    def test_depth_twelve_by_two_orbits_per_class(self):
        # At each step through depth d, T^j(m + q*2^d) is affine in q.
        # Two ordinary-map trajectories therefore determine the whole line.
        data = certificate(12)
        modulus = data["modulus"]
        survivors = set(data["whole_surviving_classes"])
        self.assertEqual(len(survivors), 226)
        self.assertEqual(data["partial_surviving_classes"], [])
        for residue in range(modulus):
            m = residue if residue >= 2 else modulus + residue
            left = checked_prefix(m, 12)
            right = checked_prefix(m + modulus, 12)
            lines = [(a - m, b - a - modulus) for a, b in zip(left, right)]
            if residue in survivors:
                self.assertTrue(all(gap >= 0 and slope >= 0 for gap, slope in lines), residue)
            else:
                self.assertTrue(any(gap < 0 and slope <= 0 for gap, slope in lines), residue)


if __name__ == "__main__":
    unittest.main()
