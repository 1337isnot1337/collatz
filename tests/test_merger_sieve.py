import json
import unittest
from pathlib import Path

from scripts.merger_sieve import certificate, merger_rules

ROOT = Path(__file__).resolve().parents[1]


def shortcut_orbit(start, depth):
    values = [start]
    for _ in range(depth):
        n = values[-1]
        values.append((3 * n + 1) // 2 if n % 2 else n // 2)
    return values


def uniformly_smaller(candidates, starts):
    # Each candidate and the starting value are affine in the class index.
    gap = starts[0] - candidates[0]
    return gap > 0 and starts[1] - candidates[1] >= gap


class MergerSieveTests(unittest.TestCase):
    def test_published_artifact(self):
        path = ROOT / "results" / "merger-depth-12.json"
        self.assertEqual(certificate(), json.loads(path.read_text()))

    def test_common_iterates_on_survivor_classes(self):
        source = json.loads((ROOT / "results" / "descent-depth-12.json").read_text())
        for residue in source["whole_surviving_classes"]:
            starts = [residue, residue + 4096]
            orbits = [shortcut_orbit(n, 12) for n in starts]
            found = set()
            bits = "".join(str(x % 2) for x in orbits[0][:-1])
            for j in range(13):
                values = [orbit[j] for orbit in orbits]
                if j and all(y % 3 == 2 for y in values):
                    sources = [(2 * y - 1) // 3 for y in values]
                    if uniformly_smaller(sources, starts):
                        self.assertEqual([shortcut_orbit(w, 1)[-1] for w in sources], values)
                        found.add("path_merger")
                if j == 12 or bits[j] != "1":
                    continue
                zero = bits.find("0", j)
                if zero == -1 or bits[zero:zero + 2] != "00":
                    continue
                sources = [(x - 1) // 2 for x in values]
                if uniformly_smaller(sources, starts):
                    for w, orbit in zip(sources, orbits):
                        self.assertEqual(shortcut_orbit(w, zero - j + 1)[-1], orbit[zero + 2])
                    found.add("odd_run_two_halvings")
                    if j == 0:
                        found.add("first_block_two_halvings")
            self.assertEqual(merger_rules(residue, 4096, 12), found, residue)

    def test_preimage_lifts(self):
        data = certificate()
        binary = data["binary_residues_without_these_prefix_mergers"]
        remaining = 0
        for r in binary:
            for n in range(r, data["combined_modulus"], data["binary_modulus"]):
                if n % 3 == 2:
                    w, steps = (2 * n - 1) // 3, 1
                elif n % 9 == 4:
                    w, steps = (8 * n - 5) // 9, 3
                else:
                    remaining += 1
                    continue
                self.assertTrue(0 < w < n)
                self.assertEqual(shortcut_orbit(w, steps)[-1], n)
        self.assertEqual(remaining, 720)
