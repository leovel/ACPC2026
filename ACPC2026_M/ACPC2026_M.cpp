// ACPC 2026 - M. Scroll Chain
#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
const ll MOD = 998244353, NEG = LLONG_MIN / 4;

struct Val { ll v; ll c; };
inline Val comb(const Val& a, const Val& b) {
    if (a.v > b.v) return a;
    if (b.v > a.v) return b;
    return { a.v, (a.c + b.c) % MOD };
}

const int MAXN = 1000005;
int go_[MAXN][26], failL[MAXN], termL[MAXN], wordEnd[MAXN];
char buf[MAXN];

int main() {
    int T; if (scanf("%d", &T) != 1) return 0;

    memset(go_, -1, sizeof go_);

    while (T--) {
        int n; scanf("%d", &n);
        vector<string> s(n); vector<ll> w(n);

        for (int i = 0; i < n; i++) { scanf("%s %lld", buf, &w[i]); s[i] = buf; }

        // 1) trie
        int cnt = 1; wordEnd[0] = 0;
        vector<int> node(n);

        for (int i = 0; i < n; i++) {
            int v = 0;
            for (char ch : s[i]) { int c = ch - 'a'; if (go_[v][c] == -1) { go_[v][c] = cnt; wordEnd[cnt] = 0; cnt++; } v = go_[v][c]; }
            wordEnd[v] = 1; node[i] = v;
        }

        // 2) links de falha (BFS) e termL[v] = terminal mais próximo na cadeia de falha
        //    (quando v é processado, go_[v][c] == -1 significa "não há filho real")
        vector<int> bfs; bfs.reserve(cnt); bfs.push_back(0);

        failL[0] = 0; termL[0] = 0;

        for (int i = 0; i < (int)bfs.size(); i++) {
            int v = bfs[i];
            if (v) termL[v] = wordEnd[v] ? v : termL[failL[v]];
            for (int c = 0; c < 26; c++) {
                int u = go_[v][c];
                if (u != -1) { failL[u] = v ? go_[failL[v]][c] : 0; bfs.push_back(u); }
                else go_[v][c] = v ? go_[failL[v]][c] : 0;
            }
        }

        // 3) árvore comprimida: nós terminais, pai = termL[fail[v]] (0 = raiz virtual)
        vector<int> cpar(cnt, -1);
        vector<vector<int>> ch(cnt);

        for (int v = 1; v < cnt; v++) if (wordEnd[v]) { cpar[v] = termL[failL[v]]; ch[cpar[v]].push_back(v); }

        // HLD iterativa na árvore comprimida a partir de 0
        vector<int> order; order.push_back(0);

        for (int i = 0; i < (int)order.size(); i++) for (int c : ch[order[i]]) order.push_back(c);

        int K = order.size();
        vector<int> sz(cnt, 1), heavy(cnt, -1), head(cnt, 0), pos(cnt, 0), dep(cnt, 0);

        for (int i = K - 1; i > 0; i--) sz[cpar[order[i]]] += sz[order[i]];
        for (int v : order) { int best = 0; for (int c : ch[v]) { dep[c] = dep[v] + 1; if (sz[c] > best) { best = sz[c]; heavy[v] = c; } } }
        {
            int cur = 0; vector<pair<int, int>> st = { { 0, 0 } };
            while (!st.empty()) {
                auto [v, h] = st.back(); st.pop_back();
                head[v] = h; pos[v] = cur++;
                for (int c : ch[v]) if (c != heavy[v]) st.push_back({ c, c });
                if (heavy[v] != -1) st.push_back({ heavy[v], h });
            }
        }

        auto lca = [&](int a, int b) {
            while (head[a] != head[b]) { if (dep[head[a]] < dep[head[b]]) swap(a, b); a = cpar[head[a]]; }
            return dep[a] < dep[b] ? a : b;
            };

        // segment tree iterativa (máximo, contagem)
        int SZ = 1; while (SZ < K) SZ <<= 1;
        vector<Val> seg(2 * SZ, Val{ NEG, 0 });

        auto update = [&](int p, Val x) { p += SZ; seg[p] = comb(seg[p], x); for (p >>= 1; p; p >>= 1) seg[p] = comb(seg[2 * p], seg[2 * p + 1]); };

        auto query = [&](int l, int r) {  // [l, r]
            Val res{ NEG, 0 };
            for (l += SZ, r += SZ + 1; l < r; l >>= 1, r >>= 1) {
                if (l & 1) res = comb(res, seg[l++]);
                if (r & 1) res = comb(res, seg[--r]);
            }
            return res;
        };

        auto pathQuery = [&](int x, int a) {      // vértices de x até a, sem incluir a
            Val res{ NEG, 0 };
            while (head[x] != head[a]) { res = comb(res, query(pos[head[x]], pos[x])); x = cpar[head[x]]; }
            if (x != a) res = comb(res, query(pos[a] + 1, pos[x]));
            return res;
        };

        // 4) DP pela ordem da lista
        Val answer{ NEG, 0 };
        vector<int> marks;

        for (int i = 0; i < n; i++) {
            marks.clear();
            int v = 0;
            for (char c : s[i]) { v = go_[v][c - 'a']; if (termL[v]) marks.push_back(termL[v]); }
            sort(marks.begin(), marks.end(), [&](int x, int y) { return pos[x] < pos[y]; });
            Val best{ 0, 1 };                           // começar a cadeia em i
            int r = marks.size();
            for (int j = 0; j < r; ) {
                int k = j; while (k < r && marks[k] == marks[j]) k++;
                int d = marks[j];
                if (k - j == 1) {                     // multiplicidade 1
                    int a = 0;                        // raiz virtual
                    if (j > 0) { int l = lca(d, marks[j - 1]); if (dep[l] > dep[a]) a = l; }
                    if (k < r) { int l = lca(d, marks[k]); if (dep[l] > dep[a]) a = l; }
                    if (a != d) best = comb(best, pathQuery(d, a));
                }
                j = k;
            }
            Val me{ best.v + w[i], best.c };
            answer = comb(answer, me);
            update(pos[node[i]], me);
        }

        printf("%lld %lld\n", answer.v, answer.c % MOD);

        // reiniciar a trie para o próximo teste
        for (int v = 0; v < cnt; v++) for (int c = 0; c < 26; c++) go_[v][c] = -1;
    }
}

