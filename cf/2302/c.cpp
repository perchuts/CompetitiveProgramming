#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll
//#define gato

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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

void solve() {
    int n; cin >> n;
    vector<int> c(n);
    for (auto& x : c) cin >> x;
    vector<vector<int>> g(n);
    for (int i = 0; i < n-1; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        g[u].pb(v), g[v].pb(u);
    }
    vector<int> vis(n);
    queue<int> q;
    int src = max_element(all(c)) - begin(c);
    for (int i = 0; i < n; ++i) {
        if (sz(g[i]) == 1 and c[i] == c[src]) src = i;
    }
    q.push(src);
    int val = n-1;
    vector<int> p(n, -1);
    int adds = 0;
    while (!q.empty()) {
        adds++;
        auto dfs = [&] (auto&& self, int u, int p) -> int {
            for (auto v : g[u]) {
                if (v == p or c[v] > c[u]) continue;
                if (c[v] == c[u]) vis[u] |= self(self, v, u);
                if (c[v] == c[u] - 1) q.push(v), vis[u] = 1;
            }
            return vis[u];
        };
        int u = q.front(); q.pop();
        p[u] = val--;
        vis[u] = 1;
        dfs(dfs, u, u);
    }
    if (adds != c[src]) {
        cout << -1 << endl;
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (vis[i] == 0) {
            cout << -1 << endl;
            return;
        }
    }
    for (int i = 0; i < n; ++i) {
        if (p[i] == -1) p[i] = val--;
    }
    for (auto x : p) cout << x+1 << " ";
    cout << endl;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) solve();
#else
    int t = 1;
    while (true) {
        int n = rnd(3, 15);
        vector<int> c(n);
        for (auto& x : c) x = rnd(1, n);
        vector<vector<int>> g(n);
        vector<ii> edg;
        for (int i = 1; i < n; ++i) {
            int v = rnd(0, i-1);
            edg.pb({i, v});
            g[i].pb(v), g[v].pb(i);
        }
        vector<int> vis(n);
        queue<int> q;
        vector<int> hidden(n);
        iota(all(hidden), 0); shuffle(all(hidden), rng);
        auto p = hidden;
        int tot = 0;
        auto dfs = [&] (auto&& self, int u, int par) -> int {
            int mx = p[u];
            for (auto v : g[u]) {
                if (v == par) continue;
                ckmax(mx, self(self, v, u));
            }
            tot += (mx == p[u]);
            return mx;
        };
        for (int i = 0; i < n; ++i) {
            tot = 0;
            dfs(dfs, i, i);
            c[i] = tot;
        }
        int src = max_element(all(c)) - begin(c);
        for (int i = 0; i < n; ++i) {
            if (sz(g[i]) == 1 and c[i] == c[src]) src = i;
        }
        q.push(src);
        int val = n-1;
        p = vector<int>(n, -1);
        int adds = 0;
        while (!q.empty()) {
            adds++;
            auto dfs = [&] (auto&& self, int u, int p) -> int {
                for (auto v : g[u]) {
                    if (v == p or c[v] > c[u]) continue;
                    if (c[v] == c[u]) vis[u] |= self(self, v, u);
                    if (c[v] == c[u] - 1) q.push(v), vis[u] = 1;
                }
                return vis[u];
            };
            int u = q.front(); q.pop();
            p[u] = val--;
            vis[u] = 1;
            dfs(dfs, u, u);
        }
        bool ok = 1;
        if (adds != c[src]) {
            ok = 0;
        }
        for (int i = 0; i < n; ++i) {
            if (vis[i] == 0) {
                ok = 0;
            }
        }
        for (int i = 0; i < n; ++i) {
            if (p[i] == -1) p[i] = val--;
        }
        vector<int> real(n);
        for (int i = 0; i < n; ++i) {
            tot = 0;
            dfs(dfs, i, i);
            real[i] = tot;
        }
        if (real != c or ok == 0) {
            cout << "Wrong answer on test " << t << endl;
            for (auto x : vis) cout << x << " ";
            cout << endl;
            cout << "src: " << src << endl;
            cout << "hidden: ";
            for (auto x : hidden) cout << x+1 << " ";
            cout << endl;
            cout << "c: ";
            for (auto x : c) cout << x << " ";
            cout << endl;
            for (auto [u, v] : edg) cout << u+1 << " " << v+1 << endl;
            cout << "Solve: ";
            for (auto x : p) cout << x+1  << " ";
            cout << endl;
            cout << "Real: ";
            for (auto x : real) cout << x << " ";
            cout << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
