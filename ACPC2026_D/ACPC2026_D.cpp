// ACPC 2026 - D. Bastet's Nap
#include <bits/stdc++.h>

using namespace std;

int R, C, V;
vector<string> gr;
vector<vector<int>> adj;
vector<int> mate, seenStamp, fromV;
int stampCnt = 0;

// procura caminho de aumento a partir do vértice livre src, sem passar por 'banned'
bool augment(int src, int banned) {
    ++stampCnt;
    queue<int> q; q.push(src);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int y : adj[x]) {
            if (y == banned || seenStamp[y] == stampCnt) continue;
            seenStamp[y] = stampCnt; fromV[y] = x;
            if (mate[y] == -1) {                     // encontrado: inverter o caminho
                while (y != -1) { int px = fromV[y], nxt = mate[px]; mate[px] = y; mate[y] = px; y = nxt; }
                return true;
            }
            q.push(mate[y]);
        }
    }
    return false;
}

int main() {
    cin >> R >> C; gr.resize(R);

    for (auto& row : gr) cin >> row;

    V = R * C; adj.assign(V, {});

    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (gr[i][j] == '.') {
        int dx[] = { 1, 0 }, dy[] = { 0, 1 };
        for (int d = 0; d < 2; d++) {
            int ni = i + dx[d], nj = j + dy[d];
            if (ni < R && nj < C && gr[ni][nj] == '.') { adj[i * C + j].push_back(ni * C + nj); adj[ni * C + nj].push_back(i * C + j); }
        }
    }

    mate.assign(V, -1); seenStamp.assign(V, 0); fromV.assign(V, -1);
    vector<int> freeCells;

    for (int v = 0; v < V; v++) if (gr[v / C][v % C] == '.') freeCells.push_back(v);
    for (int v : freeCells) if ((v / C + v % C) % 2 == 0 && mate[v] == -1) augment(v, -1);

    vector<long long> ans(V, 0);
    vector<int> vis(V, 0); int visStamp = 0;

    for (int b : freeCells) {
        vector<int> saved = mate;
        if (mate[b] != -1) { int bb = mate[b]; mate[b] = -1; mate[bb] = -1; augment(bb, b); }
        // BFS alternante a partir de todos os vértices livres (excepto b)
        ++visStamp; queue<int> q;
        for (int v : freeCells) if (v != b && mate[v] == -1) { vis[v] = visStamp; q.push(v); }
        while (!q.empty()) {
            int x = q.front(); q.pop();
            ans[x]++;                                // x fica livre em algum emp. máximo
            for (int y : adj[x]) {
                if (y == b) continue;
                int z = mate[y];
                if (z != -1 && vis[z] != visStamp) { vis[z] = visStamp; q.push(z); }
            }
        }
        mate = saved;
    }

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (j) putchar(' ');
            if (gr[i][j] == '#') putchar('#'); else printf("%lld", ans[i * C + j]);
        }
        putchar('\n');
    }
}

