// ACPC 2026 - B. Granary Roads
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
int n, q;

vector<vector<pair<int, int>>> adj;
vector<int> par, heavy, head, pos, dep, sz, inv;   // dep = nº de arestas
vector<ll> dist;                                    // dist = profundidade ponderada
vector<ll> wpos;                                    // peso da aresta (v,pai v) na posição pos[v]

struct BIT {
    int n; vector<ll> t; BIT(int n = 0) : n(n), t(n + 1, 0) {}
    void add(int i, ll v) { for (i++; i <= n; i += i & -i) t[i] += v; }
    ll sum(int i) { ll r = 0; for (i++; i > 0; i -= i & -i) r += t[i]; return r; }   // [0..i]
};

BIT B1, B2, cntB;                 // B1/B2: soma de w*cnt com actualização em intervalo
vector<ll> W;                     // W[i] = Σ wpos[0..i]

ll Wp(int i) { return i < 0 ? 0 : W[i]; }

void rangeAdd(int l, int r, ll d) {           // cnt[l..r] += d
    B1.add(l, d);
    if (r + 1 < n) B1.add(r + 1, -d);
    B2.add(l, -d * Wp(l - 1));
    if (r + 1 < n) B2.add(r + 1, d * Wp(r));
}

ll prefixWC(int x) { return x < 0 ? 0 : Wp(x) * B1.sum(x) + B2.sum(x); }   // Σ_{i<=x} w_i cnt_i
ll rangeWC(int l, int r) { return prefixWC(r) - prefixWC(l - 1); }

int main() {
    scanf("%d %d", &n, &q);
    adj.assign(n + 1, {});

    for (int i = 0; i < n - 1; i++) { int u, v, w; scanf("%d %d %d", &u, &v, &w); adj[u].push_back({ v, w }); adj[v].push_back({ u, w }); }

    par.assign(n + 1, 0); heavy.assign(n + 1, -1); head.assign(n + 1, 0); pos.assign(n + 1, 0);
    dep.assign(n + 1, 0); sz.assign(n + 1, 1); dist.assign(n + 1, 0); inv.assign(n, 0);

    vector<ll> pw(n + 1, 0);
    // ordem BFS para calcular tamanhos e filho pesado sem recursão
    vector<int> order; order.push_back(1); par[1] = 0;

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (auto [v, w] : adj[u]) if (v != par[u]) { par[v] = u; dep[v] = dep[u] + 1; dist[v] = dist[u] + w; pw[v] = w; order.push_back(v); }
    }
    for (int i = n - 1; i > 0; i--) sz[par[order[i]]] += sz[order[i]];
    for (int u : order) { int best = 0; for (auto [v, w] : adj[u]) if (v != par[u] && sz[v] > best) { best = sz[v]; heavy[u] = v; } }

    // decomposição HLD com DFS iterativa (filho pesado primeiro):
    // cada cadeia e cada subárvore ocupam posições contíguas
    int cur = 0;
    {
        vector<pair<int, int>> stk; stk.push_back({ 1, 1 });   // (vértice, cabeça)
        while (!stk.empty()) {
            auto [v, h] = stk.back(); stk.pop_back();
            head[v] = h; pos[v] = cur; inv[cur] = v; cur++;
            for (auto [c, w] : adj[v]) if (c != par[v] && c != heavy[v]) stk.push_back({ c, c });
            if (heavy[v] != -1) stk.push_back({ heavy[v], h });   // sai primeiro
        }
    }

    W.assign(n, 0);
    for (int i = 0; i < n; i++) W[i] = (i ? W[i - 1] : 0) + pw[inv[i]];

    B1 = BIT(n); B2 = BIT(n); cntB = BIT(n);
    auto pathRootUpdate = [&](int v, ll d) {     // cnt += d em todas as arestas raiz→v
        while (v) { int h = head[v]; rangeAdd(pos[h], pos[v], d); v = par[h]; }
        };

    auto pathRootQuery = [&](int v) {            // Σ w*cnt em raiz→v
        ll r = 0; while (v) { int h = head[v]; r += rangeWC(pos[h], pos[v]); v = par[h]; } return r;
        };

    // nota: a aresta da raiz tem peso 0, por isso incluí-la não muda nada
    auto lca = [&](int a, int b) {
        while (head[a] != head[b]) { if (dep[head[a]] < dep[head[b]]) swap(a, b); a = par[head[a]]; }
        return dep[a] < dep[b] ? a : b;
        };

    auto kthAnc = [&](int v, int k) {            // subir k arestas
        while (true) { int h = head[v]; if (dep[v] - dep[h] >= k) return inv[pos[v] - k]; k -= dep[v] - dep[h] + 1; v = par[h]; }
        };

    auto subCnt = [&](int v) { return cntB.sum(pos[v] + sz[v] - 1) - (pos[v] ? cntB.sum(pos[v] - 1) : 0); };

    vector<char> on(n + 1, 0); ll total = 0, sumDist = 0;

    while (q--) {
        int t; scanf("%d", &t);
        if (t == 1) {
            int v; scanf("%d", &v);
            ll d = on[v] ? -1 : 1; on[v] ^= 1;
            total += d; sumDist += d * dist[v];
            cntB.add(pos[v], d);
            pathRootUpdate(v, d);
        }
        else {
            int a, b; scanf("%d %d", &a, &b);
            if (total == 0) { puts("0"); continue; }

            int l = lca(a, b), da = dep[a] - dep[l], db = dep[b] - dep[l], len = da + db;

            auto vert = [&](int i) { return i <= da ? kthAnc(a, i) : kthAnc(b, len - i); };

            // lado(x) quando avançamos de u para x (u e x adjacentes)
            auto sideNext = [&](int u, int x) { return par[x] == u ? subCnt(x) : total - subCnt(u); };

            int lo = 0, hi = len;                 // primeiro i em que avançar não melhora
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                int u = vert(mid), x = vert(mid + 1);
                if (2 * sideNext(u, x) <= total) hi = mid; else lo = mid + 1;
            }

            int c = vert(lo);
            ll f = sumDist + total * dist[c] - 2 * pathRootQuery(c);

            printf("%lld\n", f);
        }
    }
}
