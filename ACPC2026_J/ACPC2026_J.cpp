// ACPC 2026 - J. Unit Economics

#include <bits/stdc++.h>

using namespace std;

int main() {
    int T; scanf("%d", &T);

    while (T--) {
        long long V; scanf("%lld", &V);
        long long best = LLONG_MAX;

        long long A = 1; while (A * A * A < V) A++;                   // A = ceil(cbrt V)

        for (long long a = 1; a <= A; a++) {
            long long rest = (V + a - 1) / a;                         // b*c >= rest
            long long Bm = 1; while (Bm * Bm < rest) Bm++;            // ceil(sqrt(rest))
            for (long long b = a; b <= Bm; b++) {
                long long c = max(b, (rest + b - 1) / b);
                best = min(best, 2 * (a * b + b * c + c * a));
            }
        }

        printf("%lld\n", best);
    }
}

