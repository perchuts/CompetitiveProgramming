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
    int n, m; cin >> n >> m;
    vector<ii> edg(m);
    vector<vector<int>> g(n);
    for (int i = 0; i < m; ++i) { 
        int u, v; cin >> u >> v; --u, --v;
        edg[i] = {u, v};
        g[u].pb(v), g[v].pb(v);
    }
    vector<int> par(n), lvl(n);
    iota(all(par), 0);
    auto findp = [&] (auto&& self, int u) -> int {
        return par[u] = (par[u] == u ? u : self(self, par[u]));
    };
    auto unite = [&] (int u, int v) {
        u = findp(findp, u), v = findp(findp, v);
        if (u == v) return false;
        if (lvl[u] < lvl[v]) swap(u, v);
        par[v] = u;
        if (lvl[u] == lvl[v]) lvl[u]++;
        return true;
    };
    vector<ii> mst;
    vector<vector<int>> t(n);
    for (auto [u, v] : edg) {
        if (unite(u, v)) mst.pb({u, v}), t[u].pb(v), t[v].pb(u);
    }
    vector<ii> forb;
    int T = 0;
    vector<int> in(n), out(n), h(n);
    auto dfs = [&] (auto&& self, int u, int p) -> void {
        in[u] = ++T;
        h[u] = 1 + h[p];
        for (auto v : t[u]) {
            if (v == p) continue;
            self(self, v, u);
        }
        out[u] = T;
    };
    auto is_anc = [&] (int u, int v) {
        return (in[u] <= in[v] and out[v] <= out[u]);
    };
    dfs(dfs, 0, 0);
    for (int i = 0; i < n; ++i) sort(all(t[i]), [&] (int x, int y) { return in[x] < in[y]; });
    for (auto [u, v] : edg) {
        if (h[u] > h[v]) swap(u, v);
        if (is_anc(u, v)) {
            int l = (u != 0), r = sz(t[u])-1, pos = -1;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                if (out[t[u][md]] < in[v]) l = md+1;
                else r = md-1, pos = md;
            }
            assert(pos != -1); pos = t[u][pos];
            assert(in[pos] <= in[v] and out[v] <= out[pos]);
            // que porra esta proibida?
            // de in[pos] ate in[v]-1, de out[v]+1 ate out[pos]
            forb.pb({in[pos], in[v]-1}), forb.pb({out[v]+1, out[pos]});
        } else {
            if (in[u] > in[v]) swap(u, v);
            forb.pb({1, in[u]-1});
            forb.pb({out[u]+1, in[v]-1});
            forb.pb({out[v]+1, T});
        }
    }
    vector<int> mark(T+2);
    for (auto [l, r] : forb) {
        if (l <= r) mark[l]++, mark[r+1]--;
    }
    for (int i = 2; i <= T; ++i) mark[i] += mark[i-1];
    // se nao esta marcado, entao pode ser comeco
    for (int i = 0; i < n; ++i) cout << !mark[in[i]];
    cout << endl;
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
