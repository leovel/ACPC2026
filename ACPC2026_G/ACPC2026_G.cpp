// ACPC 2026 - G. Night Watch on Aida 4

#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m; scanf("%d %d", &n, &m);

    vector<long long> a(n), b(m);

    for (auto& x : a) scanf("%lld", &x);
    for (auto& x : b) scanf("%lld", &x);

    sort(b.begin(), b.end());

    long long win = 0, lose = 0;

    for (long long x : a) {
        win += lower_bound(b.begin(), b.end(), x) - b.begin();   // b < x
        lose += b.end() - upper_bound(b.begin(), b.end(), x);     // b > x
    }

    if (win + lose == 0) { puts("-1"); return 0; }

    long long q = win + lose, g = __gcd(win, q);

    printf("%lld/%lld\n", win / g, q / g);
}

