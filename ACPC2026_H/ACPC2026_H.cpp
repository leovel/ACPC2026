// ACPC 2026 - H. Delta Canals
#include <bits/stdc++.h>

using namespace std;

struct DSU { vector<int> p; DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); } int f(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; } };

int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<int> U(m), W(m);

    for (int i = 0; i < m; i++) scanf("%d %d", &U[i], &W[i]);

    DSU dv(n + 1);

    vector<char> isTree(m, 0);
    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int a = dv.f(U[i]), b = dv.f(W[i]);
        if (a != b) { dv.p[a] = b; isTree[i] = 1; adj[U[i]].push_back(W[i]); adj[W[i]].push_back(U[i]); }
    }

    // enraizar a floresta final (BFS) e preparar binary lifting para o LCA
    int LOG = 1; while ((1 << LOG) <= n) LOG++;

    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> dep(n + 1, -1);

    for (int r = 1; r <= n; r++) if (dep[r] < 0) {
        dep[r] = 0; up[0][r] = r; queue<int> q; q.push(r);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : adj[u]) if (dep[v] < 0) { dep[v] = dep[u] + 1; up[0][v] = u; q.push(v); } }
    }
    for (int j = 1; j < LOG; j++) for (int v = 1; v <= n; v++) up[j][v] = up[j - 1][up[j - 1][v]];

    auto lca = [&](int a, int b) {
        if (dep[a] < dep[b]) swap(a, b);
        for (int j = LOG - 1; j >= 0; j--) if (dep[a] - (1 << j) >= dep[b]) a = up[j][a];
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--) if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
        return up[0][a];
        };

    DSU de(n + 1);                         // DSU sobre arestas de árvore (id = vértice filho)

    vector<int> top(n + 1);                // vértice mais alto do bloco (pai da aresta mais alta)

    for (int v = 1; v <= n; v++) top[v] = up[0][v];

    vector<int> cnt(n + 1, 0);
    int art = 0;

    auto dec = [&](int v) { if (cnt[v] == 2) art--; cnt[v]--; };
    auto inc = [&](int v) { cnt[v]++; if (cnt[v] == 2) art++; };

    // sobe de x até l e funde os blocos; devolve o bloco que contém a aresta logo abaixo de l
    auto climb = [&](int x, int l) {
        int blk = de.f(x);
        while (dep[top[blk]] > dep[l]) {
            int t = top[blk];              // t é interior ao caminho
            int nb = de.f(t);              // bloco da aresta (t, pai t)
            de.p[blk] = nb;                // top do bloco novo = top[nb] (mais alto)
            dec(t);
            blk = nb;
        }
        return blk;
    };

    for (int i = 0; i < m; i++) {
        int u = U[i], v = W[i];
        if (isTree[i]) { inc(u); inc(v); }
        else {
            int l = lca(u, v);
            int bu = (u != l) ? climb(u, l) : -1;
            int bv = (v != l) ? climb(v, l) : -1;
            if (bu != -1 && bv != -1) {
                bu = de.f(bu); bv = de.f(bv);
                if (bu != bv) {
                    // manter como representante o que tiver o top mais alto
                    if (dep[top[bu]] < dep[top[bv]]) swap(bu, bv);
                    de.p[bu] = bv;
                    dec(l);
                }
            }
        }

        printf("%d\n", art);
    }
}
