/* Independent check that a +/-1 text matrix is a Hadamard matrix.
 *
 * Usage:  gcc -O2 -o check_dense check_dense.c
 *         ./check_dense H3452.txt        (uncompressed, one line per row)
 *
 * Rows are packed into 64-bit words and compared with XOR + popcount.
 * Exact integer arithmetic, standard C only, no author code used.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "usage: %s MATRIX.txt\n", argv[0]); return 1; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror("open"); return 1; }

    char *first = NULL;
    size_t cap = 0;
    if (getline(&first, &cap, f) < 0) { fprintf(stderr, "empty file\n"); return 2; }
    int L0 = (int)strlen(first);
    while (L0 > 0 && (first[L0-1] == '\n' || first[L0-1] == '\r')) first[--L0] = 0;
    const int n = L0;                     /* order taken from the first line */
    const int W = (n + 63) / 64;
    rewind(f);

    uint64_t *M = calloc((size_t)n * W, 8);
    char *line = malloc(n + 16);
    int cnt = 0;
    while (fgets(line, n + 16, f)) {
        int L = (int)strlen(line);
        while (L > 0 && (line[L-1] == '\n' || line[L-1] == '\r')) line[--L] = 0;
        if (L == 0) continue;
        if (cnt >= n) { fprintf(stderr, "more than %d rows\n", n); return 3; }
        if (L != n) { fprintf(stderr, "row %d has length %d, expected %d\n", cnt, L, n); return 4; }
        uint64_t *r = M + (size_t)cnt * W;
        for (int j = 0; j < n; j++) {
            if (line[j] == '+') r[j >> 6] |= 1ULL << (j & 63);
            else if (line[j] != '-') { fprintf(stderr, "bad char row %d col %d\n", cnt, j); return 5; }
        }
        cnt++;
    }
    if (cnt != n) { fprintf(stderr, "%d rows, expected %d\n", cnt, n); return 6; }
    printf("order %d, %d rows read\n", n, cnt);

    long long pairs = 0, bad = 0;
    for (int i = 0; i < n; i++) {
        const uint64_t *ri = M + (size_t)i * W;
        for (int j = i + 1; j < n; j++) {
            const uint64_t *rj = M + (size_t)j * W;
            int d = 0;
            for (int w = 0; w < W; w++) d += __builtin_popcountll(ri[w] ^ rj[w]);
            if (d != n / 2) bad++;
            pairs++;
        }
    }
    printf("row pairs %lld checked, %lld bad\n", pairs, bad);

    uint64_t *T = calloc((size_t)n * W, 8);
    for (int i = 0; i < n; i++) {
        const uint64_t *ri = M + (size_t)i * W;
        for (int w = 0; w < W; w++) {
            uint64_t x = ri[w];
            while (x) {
                int b = __builtin_ctzll(x); x &= x - 1;
                int j = w * 64 + b;
                if (j < n) T[(size_t)j * W + (i >> 6)] |= 1ULL << (i & 63);
            }
        }
    }
    long long cpairs = 0, cbad = 0;
    for (int i = 0; i < n; i++) {
        const uint64_t *ri = T + (size_t)i * W;
        for (int j = i + 1; j < n; j++) {
            const uint64_t *rj = T + (size_t)j * W;
            int d = 0;
            for (int w = 0; w < W; w++) d += __builtin_popcountll(ri[w] ^ rj[w]);
            if (d != n / 2) cbad++;
            cpairs++;
        }
    }
    printf("column pairs %lld checked, %lld bad\n", cpairs, cbad);
    printf("VERDICT %s\n", (bad == 0 && cbad == 0) ? "PASS" : "FAIL");
    return (bad || cbad) ? 7 : 0;
}
