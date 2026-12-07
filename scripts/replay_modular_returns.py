"""Enumerate finite modular returns of the shortcut map, including their input words."""

import json

from replay_literature_examples import shortcut


def returning_starts(period, precision):
    modulus = 2**precision
    by_word = {}
    for start in range(2**period * modulus):
        x = start
        word = []
        for _ in range(period):
            word.append(str(x % 2))
            x = shortcut(x)
        if (x - start) % modulus == 0:
            key = "".join(word)
            if key in by_word:
                raise ValueError(f"Two returning starts for {key} at precision {precision}")
            by_word[key] = start
    return by_word


def replay():
    counts = {}
    for period in range(1, 8):
        counts[period] = []
        for precision in range(1, 8):
            by_word = returning_starts(period, precision)
            if len(by_word) != 2**period:
                raise ValueError(f"Missing returning word for {period=}, {precision=}")
            counts[period].append(len(by_word))

    # A positive start matching 1/5 for h full laps in the graph modulo 8
    # agrees with the rational point modulo 2^(3h+3).
    laps = []
    for h in range(1, 9):
        modulus = 2**(3*h + 3)
        start = pow(5, -1, modulus)
        x = start
        for step in range(3*h + 1):
            if x % 8 != (5, 4, 2)[step % 3]:
                raise ValueError(f"Lost the modular circuit at {h=}, {step=}")
            if step < 3*h:
                x = shortcut(x)
        laps.append({"laps": h, "modulus": modulus, "least_positive_start": start,
                     "endpoint_after_specified_laps": x})
    return {
        "source": "https://arxiv.org/abs/1209.3495",
        "precisions_in_each_row": list(range(1, 8)),
        "counts_by_period": counts,
        "returns_by_chronological_word_at_period_and_precision_3": returning_starts(3, 3),
        "finite_laps_of_the_rational_period_3_orbit": laps,
    }


if __name__ == "__main__":
    print(json.dumps(replay(), indent=2))
