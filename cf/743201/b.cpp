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
    int n, d; cin >> n >> d;
    vector<vector<int>> g(n);
    for (int i = 0; i < n-1; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        g[u].pb(v), g[v].pb(u);
    }
    array<vector<int>, 2> a;
    vector<int> mark(n);
    for (int i = 0; i < 2; ++i) {
        int t; cin >> t;
        a[i].resize(t);
        for (auto& x : a[i]) cin >> x, --x, mark[x] |= (i+1);
    }
    auto pre = [&] (auto&& self, int u, int p) -> void {
        for (auto v : g[u]) {
            if (v == p) continue;
            self(self, v, u);
            mark[u] |= mark[v];
        }
    };
    pre(pre, 0, 0);
    int ans = 0;
    auto dfs = [&] (auto&& self, int u, int p) -> int {
        if (mark[u] == 0) return -1;
        if (mark[u] & 1) ans += 2;
        if (mark[u] & 2) ans += 2;
        int h = 0;
        for (auto v : g[u]) {
            if (v == p) continue;
            int h2 = self(self, v, u) + 1;
            if (mark[v] != 3 and h2 > d) ans += 2;
            ckmax(h, h2);
        }
        return h;
    };
    dfs(dfs, 0, 0);
    cout << ans-4 << endl;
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
