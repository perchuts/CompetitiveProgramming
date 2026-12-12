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
const int mod = 1e9+7;
const int maxn = 3e5+100;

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
    for (int i = 0; i < n-1; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        g[u].pb(v), g[v].pb(u);
    }
    if (n == 2) {
        cout << 2 << endl;
        return;
    }
    vector dp(n, vector(2, vector(2, -n)));
    auto dfs = [&] (auto&& self, int u, int p) -> void {
        for (auto v : g[u]) {
            if (v == p) continue;
            self(self, v, u);
        }
        if (sz(g[u]) == 1) {
            dp[u][0] = {-n, 0};
            dp[u][1] = {1, -n};
            return;
        }
        int got = 0, S = 0;
        for (auto v : g[u]) {
            if (v == p) continue;
            if (max(dp[v][0][1], dp[v][1][1]) >= max(dp[v][0][0], dp[v][1][0])) got = 1;
            S += max({dp[v][0][0], dp[v][0][1], dp[v][1][0], dp[v][1][1]});
        }
        dp[u][0][got] = S;
        S = got = 0;
        for (auto v : g[u]) {
            if (v == p) continue;
            if (dp[v][0][1] >= dp[v][0][0]) got = 1;
            S += max(dp[v][0][1], dp[v][0][0]);
        }
        dp[u][1][got] = S+1;
    };
    int root = 0;
    for (int i = 0; i < n; ++i) if (sz(g[i]) > 1) root = i;
    dfs(dfs, root, root);
    int opt = max({dp[root][0][0], dp[root][1][0], dp[root][1][1]+1, dp[root][0][1]+1});
    cout << opt << endl;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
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
