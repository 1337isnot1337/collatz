import Std

namespace Collatz

/-- The ordinary map. The conjecture below concerns positive starts. -/
def ordinary (n : Nat) : Nat :=
  if n % 2 = 0 then n / 2 else 3 * n + 1

/-- One shortcut step includes the forced halving after an odd step. -/
def shortcut (n : Nat) : Nat :=
  if n % 2 = 0 then n / 2 else (3 * n + 1) / 2

def iterate (f : Nat → Nat) : Nat → Nat → Nat
  | 0, n => n
  | k + 1, n => iterate f k (f n)

def ReachesOne (f : Nat → Nat) (n : Nat) : Prop :=
  ∃ k, iterate f k n = 1

def Conjecture : Prop :=
  ∀ n, 0 < n → ReachesOne ordinary n

def StrictDescent : Prop :=
  ∀ n, 1 < n → ∃ k, iterate shortcut k n < n

private theorem odd_pair (n : Nat) (h : n % 2 ≠ 0) :
    ordinary (ordinary n) = shortcut n := by
  have he : (3 * n + 1) % 2 = 0 := by omega
  simp [ordinary, shortcut, h, he]

theorem reachesOne_iff_shortcut (n : Nat) :
    ReachesOne ordinary n ↔ ReachesOne shortcut n := by
  constructor
  · rintro ⟨k, hk⟩
    induction k using Nat.strongRecOn generalizing n with
    | ind k ih =>
      cases k with
      | zero => exact ⟨0, hk⟩
      | succ k =>
        by_cases he : n % 2 = 0
        · have hs : ordinary n = shortcut n := by simp [ordinary, shortcut, he]
          obtain ⟨j, hj⟩ := ih k (by omega) (ordinary n) hk
          exact ⟨j + 1, by simpa [iterate, ← hs] using hj⟩
        · cases k with
          | zero =>
            change ordinary n = 1 at hk
            simp [ordinary, he] at hk
            omega
          | succ k =>
            change iterate ordinary k (ordinary (ordinary n)) = 1 at hk
            rw [odd_pair n he] at hk
            obtain ⟨j, hj⟩ := ih k (by omega) (shortcut n) hk
            exact ⟨j + 1, hj⟩
  · rintro ⟨k, hk⟩
    induction k generalizing n with
    | zero => exact ⟨0, hk⟩
    | succ k ih =>
      obtain ⟨j, hj⟩ := ih (shortcut n) hk
      by_cases he : n % 2 = 0
      · exact ⟨j + 1, by simpa [iterate, ordinary, shortcut, he] using hj⟩
      · exact ⟨j + 2, by simpa [iterate, odd_pair n he] using hj⟩

private theorem iterate_pos {n : Nat} (hn : 0 < n) (k : Nat) :
    0 < iterate shortcut k n := by
  induction k generalizing n with
  | zero => exact hn
  | succ k ih =>
    apply ih
    unfold shortcut
    split <;> omega

private theorem iterate_add (f : Nat → Nat) (a b n : Nat) :
    iterate f (a + b) n = iterate f b (iterate f a n) := by
  induction a generalizing n with
  | zero => simp [iterate]
  | succ a ih => simpa only [Nat.succ_add, iterate] using ih (f n)

/-- The induction target for the project, equivalent to the ordinary conjecture. -/
theorem conjecture_iff_strictDescent : Conjecture ↔ StrictDescent := by
  constructor
  · intro h n hn
    obtain ⟨k, hk⟩ := (reachesOne_iff_shortcut n).mp (h n (by omega))
    exact ⟨k, by omega⟩
  · intro h n hn
    apply (reachesOne_iff_shortcut n).mpr
    induction n using Nat.strongRecOn with
    | ind n ih =>
      by_cases h1 : n = 1
      · exact ⟨0, h1⟩
      · obtain ⟨a, ha⟩ := h n (by omega)
        obtain ⟨b, hb⟩ := ih _ ha (iterate_pos hn a)
        exact ⟨a + b, by rwa [iterate_add]⟩

/-- An all-odd prefix in the shortcut convention, with the offset kept exact. -/
theorem odd_prefix {n q : Nat} (j : Nat) (h : n + 1 = 2 ^ j * q) :
    iterate shortcut j n + 1 = 3 ^ j * q := by
  induction j generalizing n q with
  | zero => simpa [iterate] using h
  | succ j ih =>
    rw [Nat.pow_succ, Nat.mul_right_comm] at h
    have ho : n % 2 ≠ 0 := by omega
    have hs : shortcut n + 1 = 2 ^ j * (3 * q) := by
      simp only [shortcut, ite_eq_right ho]
      rw [Nat.mul_left_comm]
      omega
    simpa only [iterate, Nat.pow_succ, Nat.mul_assoc] using ih hs

/-- Every proposed common shortcut horizon has a positive start with no descent. -/
theorem no_uniform_descent_depth (k : Nat) :
    ∃ n, 1 < n ∧ ∀ j ≤ k, n ≤ iterate shortcut j n := by
  let n := 2 ^ k * 4 - 1
  have hp : 0 < 2 ^ k := Nat.two_pow_pos k
  have hn : n + 1 = 2 ^ k * 4 := by dsimp [n]; omega
  refine ⟨n, by omega, ?_⟩
  intro j hj
  let q := 2 ^ (k - j) * 4
  have hq : n + 1 = 2 ^ j * q := by
    rw [hn]
    dsimp [q]
    rw [← Nat.mul_assoc, ← Nat.pow_add, Nat.add_sub_of_le hj]
  have hprefix := odd_prefix j hq
  have hpow : (2 : Nat) ^ j ≤ 3 ^ j := Nat.pow_le_pow_left (by decide) j
  have hle := Nat.mul_le_mul_right q hpow
  omega

end Collatz
