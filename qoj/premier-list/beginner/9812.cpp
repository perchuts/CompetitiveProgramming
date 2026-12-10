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
    vector<vector<int>> g(n);
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        g[u].pb(v), g[v].pb(u);
    }
	if ((*min_element(all(a))) == 1 or (*max_element(all(a))) == 0) {
		cout << 1 << endl;
		return;
	}
    // auxiliary graph:
    //
    // for every original edge u --- v such that u, v share a common color, create two nodes:
    //
    // uv, vu
    //
    // they represent going u->v, v->u
    //
    // now, we need to link those virtual nodes to the true nodes of the original graph
    // 
    // u(in) -> uv -> v(out) :: compress to u(in) -> v(out) s.t. c[u] = c[v] and uv exists in G
    // v(out) -> w(in) s.t. c[v] != c[w] and vw exists in G
    // we have m+2*n nodes :: 2*n nodes!!
    //
    vector<vector<int>> gg(2*n);
    vector<int> deg(2*n), dp(2*n);
    for (int i = 0; i < n; ++i) {
        for (auto j : g[i]) {
            if (a[i] == a[j]) {
                gg[i].pb(n+j);
                //cout << i << " " << n+j << endl;
                deg[n+j]++;
            } else {
                gg[i+n].pb(j);
                //cout << i+n << " " << j << endl;
                deg[j]++;
            }
        }
    }
    queue<int> q;
    int foi = 0;
    for (int i = 0; i < 2*n; ++i) {
        if (deg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        dp[u]++;
        foi++;
        for (auto v : gg[u]) {
            ckmax(dp[v], dp[u]);
            --deg[v];
            if (deg[v] == 0) q.push(v);
        }
    }
    if (foi != 2*n) {
        cout << "infinity" << endl;
    } else {
        array<array<int, 2>, 2> opts{};
        for (int i = 0; i < n; ++i) {
            // posso tentar duas vezes a cor dele
            for (auto j : gg[i]) ckmax(opts[a[i]][a[i]], dp[i]+1);
            // posso tentar uma vez a cor dele
            for (auto j : gg[n+i]) ckmax(opts[a[i]][a[i]^1], dp[n+i]+1);

        }
        cout << max(2LL, min({opts[0][0], opts[0][1], opts[1][0], opts[1][1]}) + 1) << endl;
    }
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
