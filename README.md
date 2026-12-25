# Erdős Problem #930 — 16 disjoint intervals of length >= 15 with square product

**PARTIAL result only.** This does not solve Erdős Problem #930 and does not
show that a threshold k(r) exists for any r. It improves one explicit lower
bound on such a threshold.

## Problem

Is it true that for every r there is a k such that, whenever
I_1, ..., I_r are disjoint intervals of consecutive integers, each of
length at least k, the product of all integers in all the intervals is not
a perfect power? Open; no prize. The case r = 1 is Erdős–Selfridge (1975).
Write k(r) for any valid threshold (if one exists); an explicit family of
r disjoint intervals of length at least d whose product is a perfect power
forces k(r) > d.

## Result (25 December 2026)

The 16 pairwise disjoint intervals

  [85,105] [149,166] [181,201] [206,222] [264,279] [322,336] [338,356]
  [573,589] [663,678] [771,785] [879,906] [1154,1168] [1342,1357]
  [1384,1398] [1760,1774] [2313,2329]

have lengths 21,18,21,17,16,15,19,17,16,15,28,15,16,15,15,17 (all >= 15),
and the product of all their elements is a perfect square (761 digits;
exact integer square root verified, and every prime exponent is even).
Hence any valid threshold for r = 16 satisfies

  k(16) >= 16.

## Novelty check (dated 25 December 2026)

Before computing, and again on 25 Dec 2026, we checked erdosproblems.com
(#930), OEIS, Zenodo/DataCite, erdosproblemaday recent submissions, and
December-2026 claims. The frontier found was the erdosproblemaday
submission by Nicolas Fernando Martini, PARTIAL 2026-12-20, reviewed
2026-12-21: Lean lower bounds (if pi(2rd) <= r then k(r) > d) and 14
explicit families giving k >= 9, 10, 12, 13, 14 for r = 3, 4, 5-7, 8-10,
11-16 respectively (repo rolottr/erdos-930-interval-squares, HEAD
9d3a3055); the review found nothing in DataCite for #930 in the prior
60 days. No family with r = 16 and length >= 15, and no bound k(16) >= 15
or 16, was found in searches on 25 Dec 2026. Our k(16) >= 16 improves the
recorded k(16) >= 14 by 2. No claim is made for other r.

## Method

For an interval I, its squarefree kernel is the xor (over GF(2)) of the
prime-exponent parity vectors of its elements; a family has square product
iff the xor of its interval kernels is zero. We anneal over interval
positions/lengths (`anneal930.c`, deterministic xorshift RNG): objective =
popcount of the xor of kernels plus an overlap penalty, incremental xor
updates, lengths in [d, 2d], starts in [1, M]. The witness above was found
with r=16, d=15, M=3000, 30M iterations/restart, 8 restarts, seed 201
(restart 7, iteration 24,925,838; see results.log). Earlier pilots reached
popcount 4 (r=16,d=14), 5 (r=20,d=14 and r=24,d=13), 8 (r=32,d=14) and 2
(r=16,d=15, M=2000); a HiGHS MIP formulation (binary interval selection,
parity rows) proved infeasibility for starts <= 1200 at r=16,d=14 but did
not find a family. The claim rests only on the explicit intervals.

## Verification

`python3 verify930.py` (independent of the annealer): checks 16 intervals,
all lengths >= 15, pairwise disjoint; multiplies all elements exactly,
checks isqrt(P)^2 == P; independently recomputes prime-exponent parities
by trial division (none odd). Negative controls: extending the first
interval by one element, or shrinking the last by one, destroys squareness.
Output in verification.log: ALL CHECKS PASS.

Reproduce the search (optional; ~3.5 minutes, use nice):
  gcc -O3 -o anneal930 anneal930.c -lm
  ./anneal930 16 15 3000 30000000 8 201

## Disclosure

Produced with AI assistance (Muse Spark 1.3) at the request and with the
authorisation of David Balsa <davidbp87@gmail.com>, who has not personally
checked the mathematics. Not human peer reviewed. Publication pending;
proposed repository name: erdos-930-interval-squares-k16.
