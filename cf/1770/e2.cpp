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
const int maxn = 3e5+100;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

void solve() {
    auto fexp = [&] (int b, int e) {
        int ans = 1;
        while (e) {
            if (e&1) ans = ans * b % mod;
            e /= 2, b = b * b % mod;
        }
        return ans;
    };
    int n, k; cin >> n >> k;
    vector<int> mark(n), a(k);
    for (auto& x : a) cin >> x, --x, mark[x] = 1;
    vector<vector<ii>> g(n);
    vector<ii> edg;
    for (int i = 0; i < n-1; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        edg.pb({u, v});
        g[u].pb({v, i});
        g[v].pb({u, i});
    }
    vector<int> subt(n);
    auto pre = [&] (auto&& self, int u, int p) -> void {
        for (auto [v, pp] : g[u]) {
            if (v == p) continue;
            self(self, v, u);
            subt[u] += subt[v];
        }
        subt[u]++;
    };
    pre(pre, 0, 0);
    vector<array<int, 2>> dp(n, {0, 0});
    int inv2 = (mod+1)/2;
    auto dfs = [&] (auto&& self, int u, int p, int idp) -> void {
        int leaf = 1;
        for (auto [v, id] : g[u]) {
            if (v == p) continue;
            self(self, v, u, id);
            leaf = 0;
        }
        if (leaf) {
            dp[u][1] = mark[u], dp[u][0] = mark[u]^1;
            return;
        }
        // i want everyone controlled!
        sort(all(g[u]), [&] (ii xx, ii yy) {
            return xx.second < yy.second;
        });
        int z = 0, pp = 1;
        for (auto [v, id] : g[u]) {
            if (idp <= id) break;
            z = (z + pp * dp[v][1] % mod * inv2) % mod;
            pp = pp * (dp[v][0] + dp[v][1] * inv2) % mod;
        }
        dp[p][1] = z, dp[p][0] = (mod+1-z) % mod;
    };
    dfs(dfs, 0, 0, -1);
    int ans = 0;
    for (auto [u, v] : edg) {
        if (subt[u] > subt[v]) swap(u, v);
        // no one ever passes anywhere...

    }
    // dp[u][0]: everyone below is controlled
    // dp[u][1]: there is someone right here!!
    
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
