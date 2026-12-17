// ACPC 2026 - C. The Hint Chain
//

#include <bits/stdc++.h>

using namespace std;
int main() {
	int n, m, k, s;
	scanf("%d %d %d %d", &n, &m, &k, &s);
	vector<array<int, 3>> msg(m);

	for (auto& [t, u, v] : msg) scanf("%d %d %d", &t, &u, &v);

	sort(msg.begin(), msg.end()); // processar por ordem de tempo
	
	vector<char> knows(n + 1, 0); vector<int> used(n + 1, 0);

	knows[s] = 1;
	for (auto &[t, u, v] : msg)
		if (knows[u] && used[u] < k) { used[u]++; knows[v] = 1; }

	printf("%d\n", (int)count(knows.begin(), knows.end(), 1));
}