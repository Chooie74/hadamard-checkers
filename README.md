# Hadamard checkers — Caveman Research Lab (CRL)

Two independent implementations for checking that a published +/-1 text
matrix is a Hadamard matrix. Neither imports, reuses, or is derived from any
matrix author's verification code.

- `check_hadamard.py` — Python 3, standard library only. Packs rows into
  big integers, checks every row pair and every column pair by Hamming
  distance, plus 500 seeded random dot-product spot checks.
  Usage: `python3 check_hadamard.py FILE` (FILE may be the plain text
  matrix or the gzip-compressed original).
- `check_dense.c` — C, standard library only, 64-bit word packing, checks
  every row pair and every column pair.
  Usage: `gcc -O2 -o check_dense check_dense.c && ./check_dense MATRIX.txt`
  (uncompressed matrix, one line per row).

A matrix passes only if every pair of distinct rows and every pair of
distinct columns has inner product 0, i.e. H H^T = H^T H = nI, in exact
integer arithmetic.

## Verification runs with these checkers

Used by Caveman Research Lab to independently verify the matrices published
by silverdavi in
[silverdavi/hadamard-matrices](https://github.com/silverdavi/hadamard-matrices):

- Orders 3452, 3628, 3788, 4348, 5884, 6284 — verified 30 December 2026.
- Order 9692 — verified 1 January 2027.

Results are posted on
[Issue #1](https://github.com/silverdavi/hadamard-matrices/issues/1) of that
repository. The checks verify the matrices as published (existence); novelty
relative to the literature rests on the survey table cited in that
repository's README, which CRL did not audit.
