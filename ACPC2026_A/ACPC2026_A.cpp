// ACPC 2026 - A. Papyrus Banners

#include <bits/stdc++.h>

using namespace std;

string s;

bool can(int k) {
    int a = 0, c1 = 0, p = 0, c2 = 0;
    for (char ch : s) {
        if (ch == 'A') { if (a < k) a++; }
        else if (ch == 'C') {
            if (a > c1 && c1 < k) c1++;
            else if (p > c2) c2++;
        }
        else if (ch == 'P') { if (c1 > p && p < k) p++; }
    }
    return c2 >= k;
}

int main() {
    cin >> s;

    int lo = 0, hi = s.size() / 4;

    while (lo < hi) {                            // maior k com can(k)
        int mid = (lo + hi + 1) / 2;
        if (can(mid)) lo = mid; else hi = mid - 1;
    }

    cout << lo << "\n";
}

