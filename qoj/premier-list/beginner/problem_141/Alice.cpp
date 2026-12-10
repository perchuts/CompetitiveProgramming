#include "Alice.h"
#include <bits/stdc++.h>



std::vector <int> Alice(int n, int m, std::vector <int> u, std::vector <int> v, std::vector <int> c) {
    using namespace std;
	vector<int> deg(n);
    for (int i = 0; i < m; ++i) deg[u[i]]++, deg[v[i]]++;
    vector<int> dica;
    for (int i = 0; i < n; ++i) {
        if (deg[i] >= 8) {
            dica.push_back(c[i]&1);
            dica.push_back(c[i]>>1&1);
		}
    }
    return dica;
}
