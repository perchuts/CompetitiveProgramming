#include "Bob.h"
#include <bits/stdc++.h>

std::vector <int> Bob(int n, int m, std::vector <int> u, std::vector <int> v, std::vector <int> x) {
	using namespace std;
    vector<vector<int>> g(n);
    vector<int> deg(n), cor(n), cols(8);
    for (int i = 0; i < m; ++i) deg[u[i]]++, deg[v[i]]++, g[u[i]].push_back(v[i]), g[v[i]].push_back(u[i]);
	int ptr = 0;
    for (int i = 0; i < n; ++i) {
        if (deg[i] >= 8) {
			cor[i] = 2 * x[ptr+1] + x[ptr], ptr += 2;
		}
    }
	vector<int> vis(n), cor2(n);
	auto dfs = [&] (auto&& self, int a) -> void {
		vis[a] = 1;
		for (auto b : g[a]) {
            if (deg[b] < 8 or vis[b] or cor[b] != cor[a]) continue;
			cor2[b] = 1 ^ cor2[a];
			self(self, b);
		}
	};
	for (int i = 0; i < n; ++i) {
        if (deg[i] < 8) continue;
		if (!vis[i]) dfs(dfs, i);
		cor[i] = 2 * cor[i] + cor2[i];
	}
    for (int w = 0; w < n; ++w) {
		if (deg[w] >= 8) continue;
        for (int i = 0; i < 8; ++i) cols[i] = 0;
        for (auto z : g[w]) cols[cor[z]] = 1;
        for (int i = 0; i < 8; ++i) {
            if (cols[i] == 0) {
                cor[w] = i;
                break;
            }
        }
    }

	return cor;
}
