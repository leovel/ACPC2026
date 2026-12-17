// ACPC 2026 - F. Number Pyramid
#include <bits/stdc++.h>

using namespace std;

const long long MOD = 1e9 + 7;

int main() {
    int T; scanf("%d", &T);

    while (T--) {
        long long n; int k; scanf("%lld %d", &n, &k);
        long long N = n - 1;

        // dp[carry][cnt][cmp]
        static long long dp[2][62][3], nd[2][62][3];
        memset(dp, 0, sizeof dp);
        dp[0][0][1] = 1;                                  // nenhum bit visto: "igual"

        for (int bit = 0; bit < 62; bit++) {

            memset(nd, 0, sizeof nd);

            int nb = (N >> bit) & 1;

            for (int c = 0; c < 2; c++) for (int cnt = 0; cnt <= k; cnt++) for (int cmp = 0; cmp < 3; cmp++) {

                long long cur = dp[c][cnt][cmp];

                if (!cur) continue;

                for (int x = 0; x < 2; x++) for (int y = 0; y < 2; y++) {
                    int sum = x + y + c, sb = sum & 1, nc = sum >> 1;
                    int ncnt = min(k, cnt + nc);
                    // o bit actual é mais significativo do que os anteriores
                    int ncmp = sb < nb ? 0 : (sb > nb ? 2 : cmp);
                    nd[nc][ncnt][ncmp] = (nd[nc][ncnt][ncmp] + cur) % MOD;
                }
            }

            memcpy(dp, nd, sizeof dp);
        }

        // no fim: sem carry pendente (a+b < 2^62) e a+b <= N
        long long ans = (dp[0][k][0] + dp[0][k][1]) % MOD;

        printf("%lld\n", ans);
    }
}

