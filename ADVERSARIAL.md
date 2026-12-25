# Adversarial checks — #930

- Length convention: length = number of integers in the interval
  (b-a+1); minimum here is exactly 15, matching the "length at least k"
  wording and Martini's d convention (family length d forces k > d).
  Hence k(16) >= 16, not merely 15.
- Perfect power vs square: a square is a perfect power (exponent 2), so
  the family obstructs any threshold k <= 15 for r = 16. No claim that
  the product is a higher power.
- Disjointness checked on sorted intervals (strict gaps; adjacency would
  also be allowed but does not occur: smallest gap is [322,336]/[338,356]).
- Two independent squareness checks: exact isqrt of the 761-digit product,
  and trial-division prime-exponent parity (no odd exponents).
- Negative controls: [85,106] in place of [85,105] gives odd exponents
  (incl. 2 and 53); [2313,2328] in place of [2313,2329] is non-square.
- No monotonicity extrapolation: nothing claimed for r != 16 (subfamilies
  and extensions need not have square product).
- Novelty compared against Martini 2026-12-20/21 (k>=14 for r=11-16),
  the latest frontier found 25 Dec 2026; DataCite/Zenodo/OEIS checked.
