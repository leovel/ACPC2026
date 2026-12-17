// ACPC 2026 - N. Chariot Tour

#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<vector<long long>> w(n, vector<long long>(n, -1));

    for (int i = 0; i < m; i++) { int u, v; long long c; scanf("%d %d %lld", &u, &v, &c); u--; v--; w[u][v] = w[v][u] = c; }

    if (n == 1) { puts("0"); return 0; }

    const long long NEG = LLONG_MIN / 4;

    // dp[mask][p][l]: melhor pontuação de um caminho que visita mask e termina em p -> l
    vector<long long> dp((size_t)(1 << n) * n * n, NEG);

    auto id = [&](int mask, int p, int l) { return ((size_t)mask * n + p) * n + l; };

    for (int p = 0; p < n; p++) for (int l = 0; l < n; l++)
        if (p != l && w[p][l] >= 0) dp[id((1 << p) | (1 << l), p, l)] = w[p][l];

    long long best = -1;

    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) < 2) continue;
        for (int p = 0; p < n; p++) if (mask >> p & 1)
            for (int l = 0; l < n; l++) {
                long long cur = dp[id(mask, p, l)];

                if (cur == NEG) continue;

                if (mask == (1 << n) - 1) { best = max(best, cur); continue; }

                for (int c = 0; c < n; c++) {
                    if ((mask >> c & 1) || w[l][c] < 0) continue;
                    long long val = cur + w[l][c] + (w[p][c] >= 0 ? w[p][c] : 0);
                    long long& dst = dp[id(mask | (1 << c), l, c)];
                    dst = max(dst, val);
                }
            }
    }

    printf("%lld\n", best);
}

