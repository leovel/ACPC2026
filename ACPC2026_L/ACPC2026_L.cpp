// ACPC 2026 - L. Robot Lineup

#include <bits/stdc++.h>

using namespace std;

int n; vector<long long> x;

long long g(long long d) {
    vector<long long> y(n);

    for (int i = 0; i < n; i++) y[i] = x[i] - (long long)i * d;

    nth_element(y.begin(), y.begin() + n / 2, y.end());

    long long med = y[n / 2], c = 0;

    for (long long v : y) c += llabs(v - med);

    return c;
}

int main() {
    scanf("%d", &n); x.resize(n);

    for (auto& v : x) scanf("%lld", &v);

    sort(x.begin(), x.end());

    if (n == 1) { puts("0"); return 0; }

    long long lo = 1, hi = 4000001; // d maior que isto nunca compensa

    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (g(mid + 1) - g(mid) >= 0) hi = mid; else lo = mid + 1;
    }

    printf("%lld\n", g(lo));
}

