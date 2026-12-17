// ACPC 2026 - K. Giza Workshops

#include <bits/stdc++.h>

using namespace std;

struct Dinic {

    struct E { int to; long long cap; };

    vector<E> e; vector<vector<int>> g; vector<int> lvl, it;

    Dinic(int n) : g(n), lvl(n), it(n) {}

    void add(int u, int v, long long c) { g[u].push_back(e.size()); e.push_back({ v, c }); g[v].push_back(e.size()); e.push_back({ u, 0 }); }

    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1); lvl[s] = 0; queue<int> q; q.push(s);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int id : g[u]) if (e[id].cap > 0 && lvl[e[id].to] < 0) { lvl[e[id].to] = lvl[u] + 1; q.push(e[id].to); } }
        return lvl[t] >= 0;
    }

    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = it[u]; i < (int)g[u].size(); i++) {
            int id = g[u][i]; int v = e[id].to;
            if (e[id].cap > 0 && lvl[v] == lvl[u] + 1) {
                long long d = dfs(v, t, min(f, e[id].cap));
                if (d > 0) { e[id].cap -= d; e[id ^ 1].cap += d; return d; }
            }
        }
        return 0;
    }

    long long maxflow(int s, int t) {
        long long f = 0;
        while (bfs(s, t)) { fill(it.begin(), it.end(), 0); long long d; while ((d = dfs(s, t, LLONG_MAX)) > 0) f += d; }
        return f;
    }
};

int main() {
    int n, m; scanf("%d %d", &n, &m);
    int S = n, T = n + 1;

    Dinic D(n + 2);

    const long long INF = (long long)4e18 / 4;
    long long base = 0;

    for (int i = 0; i < n; i++) {
        long long p; scanf("%lld", &p);
        if (p > 0) { D.add(S, i, p); base += p; }
        else if (p < 0) D.add(i, T, -p);
    }

    for (int i = 0; i < m; i++) {
        int type, u, v; scanf("%d %d %d", &type, &u, &v); u--; v--;
        if (type == 1) D.add(u, v, INF);
        else { long long c; scanf("%lld", &c); D.add(u, v, c); }
    }

    long long cut = D.maxflow(S, T);

    // alcançáveis a partir de s (arestas com capacidade residual > 0)
    vector<char> fromS(n + 2, 0), toT(n + 2, 0);
    {
        queue<int> q; q.push(S); fromS[S] = 1;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int id : D.g[u]) if (D.e[id].cap > 0 && !fromS[D.e[id].to]) { fromS[D.e[id].to] = 1; q.push(D.e[id].to); } }
    }

    // vértices que alcançam t: BFS inversa (u->v com cap residual > 0, vindo de v)
    {
        queue<int> q; q.push(T); toT[T] = 1;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int id : D.g[v]) {
                int u = D.e[id].to; /* aresta inversa id^1 vai de u para v */
                if (D.e[id ^ 1].cap > 0 && !toT[u]) { toT[u] = 1; q.push(u); }
            }
        }
    }

    printf("%lld\n", base - cut);
    string res(n, 'S');

    for (int i = 0; i < n; i++) res[i] = fromS[i] ? 'A' : (toT[i] ? 'N' : 'S');

    printf("%s\n", res.c_str());
}
