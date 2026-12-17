// ACPC 2026 - I. Tomb Tunnels
#include <bits/stdc++.h>

using namespace std;

int main() {

    int n, m; scanf("%d %d", &n, &m);

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) { int u, v; scanf("%d %d", &u, &v); adj[u].push_back({ v, i }); adj[v].push_back({ u, i }); }

    vector<int> tin(n + 1, 0), low(n + 1, 0), it(n + 1, 0), pe(n + 1, -1), mark(n + 1, 0);

    int timer = 0, stamp = 0;
    long long ans = 0;

    vector<pair<int, int>> estk;                    // pilha de arestas (u,v)

    for (int r = 1; r <= n; r++) {

        if (tin[r]) continue;
        long long compSize = 0;
        vector<int> st = { r };
        tin[r] = low[r] = ++timer; compSize++;

        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)adj[u].size()) {
                auto [v, id] = adj[u][it[u]++];
                if (id == pe[u]) continue;           // não voltar pela mesma aresta
                if (!tin[v]) {
                    estk.push_back({ u, v });
                    pe[v] = id; tin[v] = low[v] = ++timer; compSize++;
                    st.push_back(v);
                }
                else if (tin[v] < tin[u]) {        // aresta de retorno
                    estk.push_back({ u, v });
                    low[u] = min(low[u], tin[v]);
                }
            }
            else {
                st.pop_back();
                if (st.empty()) break;
                int p = st.back();
                low[p] = min(low[p], low[u]);
                if (low[u] >= tin[p]) {              // p separa o bloco que contém (p,u)
                    ++stamp; long long cnt = 0;
                    while (true) {
                        auto [x, y] = estk.back(); estk.pop_back();
                        if (mark[x] != stamp) { mark[x] = stamp; cnt++; }
                        if (mark[y] != stamp) { mark[y] = stamp; cnt++; }
                        if (x == p && y == u) break;
                    }
                    ans -= cnt * (cnt - 1) / 2;
                }
            }
        }
        ans += compSize * (compSize - 1) / 2;
    }

    printf("%lld\n", ans);
}

