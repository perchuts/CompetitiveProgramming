#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ii = pair<int,int>;
using iii = tuple<int,int,int>;

const int inf = 2e9+1;
const int mod = (119<<23)+1;
const int maxn = 3e5+10;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

void solve() {
    int n; cin >> n;
    vector<vector<int>> g(n);
    vector<array<int, 2>> foi(n), deg(n);
    for (int i = 0; i < 2*n-2; ++i) {
        int u, v; cin >> u >> v;
        --u, --v;
		if (u == v) {
			cout << 0 << endl;
			return;
		}
        if (u < v) swap(u, v);
        deg[u][0]++, deg[v][1]++;
        g[u].pb(v), g[v].pb(u);
    }
    queue<ii> q;
    for (int i = 0; i < n; ++i) {
        if (deg[i][0] == 1) q.push({i, 0});
        if (deg[i][1] == 1) q.push({i, 1});
    }
    while (!q.empty()) {
        auto [u, t] = q.front(); q.pop();
        foi[u][t] = 1;
		//cout << "morreu: " << u+1 << " " << t << endl;
        deg[u][t]--;
        for (auto v : g[u]) {
            int t2 = (v < u);
            if (t == t2 or foi[v][t2]) continue;
            deg[v][t2]--;
            if (deg[v][t2] == 1) q.push({v, t2});
        }
    }
    for (int i = 0; i < n; ++i) {
        if (deg[i][0] != 0 and deg[i][0] != 2) {
            cout << 0 << endl;
            return;
        }
        if (deg[i][1] != 0 and deg[i][1] != 2) {
            cout << 0 << endl;
            return;
        }
    }
    int ans = 1;
    vector<array<int, 2>> vis(n);
    auto dfs = [&] (auto&& self, int u, int t) -> void {
        vis[u][t] = 1;
		//cout << u << " " << t << endl;
        for (auto v : g[u]) {
            int t2 = (v < u);
            if (t == t2 or foi[v][t2] or vis[v][t2]) continue;
            self(self, v, t2);
        }
    };
    for (int i = 1; i < n; ++i) {
        if (!vis[i][0] and !foi[i][0]) {
            ans = 2 * ans % mod;
            dfs(dfs, i, 0);
			//cout << "fim" << endl;
        }
    }
	for (int i = 0; i < n-1; ++i) {
        if (!vis[i][1] and !foi[i][1]) {
            ans = 2 * ans % mod;
            dfs(dfs, i, 1);
			//cout << "fim" << endl;
        }
	}
    cout << ans << endl;
}

int32_t main() {_
#ifndef gato
    int t = 1; //cin >> t;
    while(t--) solve();
#else
    int t = 1;
    while (true) {
        int my = solve(), ans = brute();
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
