# Erdős problem #622 — exact cycle-spanned minima for n=2,3,4,5,6

**Finite partial result only.** #622 is already resolved
asymptotically (below); this package claims no asymptotic result and
is not prize-eligible. It tabulates exact finite minima and explicit
upper-bound witnesses. Selected 2026-12-26: no pre-existing
`publish-622/` and zero mentions of 622 in `RESEARCH.md` (grep).

## Problem and prior work (declared)

#622 (Erdős–Faudree): let G be a regular graph on 2n vertices of
degree n+1. Must G have >>2^(2n) subsets spanned by a cycle (i.e.
vertex sets of cycles in G)? Erdős noted at least (1/2+o(1))2^(2n)
subsets are not on a cycle; with minimum degree n+1, or degree n,
the answer is no (K_{n,n} examples). Draganić–Keevash–Müyesser
(2025) resolved it with the asymptotically tight bound
(1/2+o(1))2^(2n) cycle-spanned subsets. Searches on 2026-12-26
(OEIS by description incl. b-files/Links of candidates found,
Zenodo/DataCite, erdosproblemaday, December 2026 claims) located no
exact finite table for n<=5; erdosproblems.com/622 showed 0 proof
claims. This is a negative search, not a priority/novelty claim, and
the problem is not untouched.

## Result

Let m(n) be the minimum, over (n+1)-regular graphs on 2n vertices,
of the number of cycle-spanned subsets. Exact values
(`data/reps.txt`, all complement isomorphism types):

- m(2)=5 (of 16 subsets), m(3)=30 (of 64), m(4)=137 (of 256),
  m(5)=566 (of 1024), m(6)=2466 (of 4096).

The n=5 minimum is attained when the complement is K4 + K_{3,3}
(rep 2 in `data/reps.txt`, 566; next type 621). The m(6) value and the
improved upper bound m(7)<=10197 (of 16384) come from the Erdős Problem
a Day review of 2026-12-27 (submission otjg56), which enumerated all
1547 complement types for n=6; that exactness is cited to the reviewer,
not independently reproduced here. What is verified here
(`code/pattern622.c`, log `logs/pattern622.log`) is the attaining /
upper-bound construction: n-1 independent vertices joined to all of a
2-regular graph on the remaining n+1 vertices (a triangle plus a
4-cycle for n=6, giving exactly 2466 cycle-spanned subsets, so
m(6)<=2466; a triangle plus a 5-cycle for n=7, giving 10197, so
m(7)<=10197; the same pattern with two triangles gives m(5)<=566,
matching the exact value above). These supersede the earlier circulant
upper bounds m(6)<=2961, m(7)<=13506 in `data/upper_bounds.csv`.

## Method

Complement H of G is (n-2)-regular on 2n vertices.
`code/enum_complements.c` (gcc, nice -n 10) enumerates all labelled
H vertex-by-vertex, classifies up to isomorphism (invariant buckets
+ backtracking isomorphism test; 21 types for n=5, 11,180,820
labelled cubic graphs), and counts cycle-spanned subsets of G by
subset DP for a Hamiltonian cycle in each induced subgraph.

## Verification (adversarial, second implementation)

`code/verify.py` (log `logs/run.log`, PASS): reparses reps, checks
regularity, recomputes every spanned count in Python (brute
permutations for 2n<=8, independent DP for 2n=10), checks reps are
pairwise non-isomorphic, recounts labelled complements in Python
for 2n<=8 matching the C totals, and detects a tampered count
(negative control). Completeness for n=5 rests on the C enumeration
logic (declared); its labelled total and type count are printed in
`data/reps.txt` for external comparison.

## Reproduce

    ./run.sh

Repository: https://github.com/davidbp87-droid/erdos-622-cycle-spanned-subsets

## Disclosure

Author / submitter: David Balsa <davidbp87@gmail.com>. Publication
consent: yes. Produced with AI assistance, Muse (Meta) Spark 1.3.
David Balsa authorized this work and did not personally check the
mathematics. Not peer reviewed.
