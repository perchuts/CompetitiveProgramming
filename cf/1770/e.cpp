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
    vector<int> mark(n), a(k), par(n);
    for (auto& x : a) cin >> x, --x, mark[x] = 1;
    vector<vector<ii>> g(n);
    vector<ii> edg;
    for (int i = 0; i < n-1; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        edg.pb({u, v});
        g[u].pb({v, i});
        g[v].pb({u, i});
    }
    vector<array<int, 2>> dp(n, {0, 0});
    for (int i = 0; i < n; ++i) dp[i][0] = mark[i]^1, dp[i][1] = mark[i];
    vector<int> subt(n);
    auto pre = [&] (auto&& self, int u, int p) -> void {
        par[u] = p;
        subt[u] = 0;
        for (auto [v, pp] : g[u]) {
            if (v == p) continue;
            self(self, v, u);
            subt[u] += subt[v];
        }
        subt[u] += dp[u][1];
        subt[u] %= mod;
    };
    pre(pre, 0, 0);
    int inv2 = (mod+1)/2;
    int ans = 0;
    for (auto [u, v] : edg) {
        if (par[v] == u) swap(u, v);
        array<int, 2> uu{}, vv{};
        // 0, 0
        int z = dp[u][0]*dp[v][0] % mod;
        uu[0] = (uu[0] + z) % mod, vv[0] = (vv[0] + z) % mod;
        z = dp[u][1]*dp[v][1] % mod;
        uu[1] = (uu[1] + z) % mod, vv[1] = (vv[1] + z) % mod;
        int p = 0;
        z = dp[u][1]*dp[v][0] % mod * inv2 % mod;
        ans = (ans + (subt[u]-1)*(k-subt[u]+1)%mod*z%mod) % mod;
        p = (p + z) % mod;
        uu[0] = (uu[0] + z) % mod, vv[1] = (vv[1] + z) % mod; 
        uu[1] = (uu[1] + z) % mod, vv[0] = (vv[0] + z) % mod; 
        z = dp[u][0]*dp[v][1] % mod * inv2 % mod;
        ans = (ans + (subt[u]+1)*(k-subt[u]-1)%mod*z%mod) % mod;
        p = (p + z) % mod;
        uu[1] = (uu[1] + z) % mod, vv[0] = (vv[0] + z) % mod; 
        uu[0] = (uu[0] + z) % mod, vv[1] = (vv[1] + z) % mod; 
        ans = (ans + (1+mod-p)*(subt[u])%mod*(k-subt[u])) % mod;
        swap(dp[u], uu), swap(dp[v], vv);
        //for (int i = 0; i < n; ++i) cout << dp[i][0] << " " << dp[i][1] << endl;
        //cout << endl;
    }
    pre(pre, 0, 0);
    int z = fexp(k*(k-1)/2%mod, mod-2);
    ans = ans * z % mod;
    cout << ans%mod << endl;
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
