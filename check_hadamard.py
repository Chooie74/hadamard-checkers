#!/usr/bin/env python3
"""Independent check that a +/-1 matrix file is a Hadamard matrix.

Usage:  python3 check_hadamard.py FILE

FILE may be the plain text matrix (one line per row, '+' and '-') or the
gzip-compressed original (H3452.txt.gz). Only the Python standard library
is used. No part of the author's verification code is imported or run.
"""
import gzip, hashlib, random, sys

if len(sys.argv) > 1:
    path = sys.argv[1]
else:
    path = 'H3452.txt.gz'
    print('no file given, trying', path)

raw = open(path, 'rb').read()
if raw[:2] == b'\x1f\x8b':
    raw = gzip.decompress(raw)
print('file             :', path)
print('bytes            :', len(raw))
print('sha256           :', hashlib.sha256(raw).hexdigest())

text = raw.decode('ascii')
lines = text.split('\n')
if lines and lines[-1] == '':
    lines.pop()
n = len(lines)
print('lines            :', n)
for i, l in enumerate(lines):
    if len(l) != n:
        sys.exit('row %d has length %d, expected %d' % (i, len(l), n))
    if set(l) - set('+-'):
        sys.exit('row %d has characters outside + and -' % i)
print('shape            : %d x %d, alphabet + and - only' % (n, n))

try:
    (0).bit_count()
    popcount = int.bit_count
except AttributeError:                       # Python < 3.10
    popcount = lambda x: bin(x).count('1')

rows = [int(l.replace('+', '1').replace('-', '0')[::-1], 2) for l in lines]
half = n // 2

bad = 0
pairs = 0
for i in range(n):
    ri = rows[i]
    for j in range(i + 1, n):
        if popcount(ri ^ rows[j]) != half:
            bad += 1
        pairs += 1
print('row pairs        :', pairs, 'checked,', bad, 'bad')

cols = [0] * n
for i, l in enumerate(lines):
    bit = 1 << i
    for j, ch in enumerate(l):
        if ch == '+':
            cols[j] |= bit
cbad = 0
cpairs = 0
for i in range(n):
    ci = cols[i]
    for j in range(i + 1, n):
        if popcount(ci ^ cols[j]) != half:
            cbad += 1
        cpairs += 1
print('column pairs     :', cpairs, 'checked,', cbad, 'bad')

# independent spot check with direct +/-1 integer dot products
random.seed(20261230)
sample = set()
while len(sample) < 500:
    a, b = random.randrange(n), random.randrange(n)
    if a != b:
        sample.add((min(a, b), max(a, b)))
sbad = 0
for a, b in sample:
    ra = [1 if c == '+' else -1 for c in lines[a]]
    rb = [1 if c == '+' else -1 for c in lines[b]]
    if sum(x * y for x, y in zip(ra, rb)) != 0:
        sbad += 1
print('spot-check pairs :', len(sample), 'dot products,', sbad, 'nonzero')

ok = (bad == 0 and cbad == 0 and sbad == 0)
print('VERDICT', 'PASS' if ok else 'FAIL')
print('PASS means every pair of distinct rows, and every pair of distinct')
print('columns, has inner product 0, so H H^T = H^T H = %d I.' % n)
sys.exit(0 if ok else 1)
