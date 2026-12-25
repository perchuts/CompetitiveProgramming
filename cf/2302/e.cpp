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
    vector g(2, vector(n, vector<int>()));
    vector gr(2, vector(n, vector<int>()));
    vector deg(2, vector(n, 0));
    auto pos = deg;
    array<vector<int>, 2> topo;
    for (int j = 0; j < 2; ++j) {
        for (int i = 0; i < m; ++i) {
            int u, v; cin >> u >> v; --u, --v;
            g[j][u].pb(v);
            gr[j][v].pb(u);
            deg[j][v]++;
        }
        queue<int> q;
        for (int i = 0; i < n; ++i) if (deg[j][i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            pos[j][u] = sz(topo[j]);
            topo[j].pb(u);
            for (auto v : g[j][u]) {
                --deg[j][v];
                if (deg[j][v] == 0) q.push(v);
            }
        }
    }
    vector<ii> ans;
    for (int i = 0; i < n; ++i) {
        sort(all(gr[0][i]), [&] (int x, int y) { return pos[0][x] > pos[0][y]; });
    }
    for (auto u : topo[1]) {
        for (auto v : gr[0][u]) {
            if (pos[1][v] > pos[1][u]) ans.pb({v, u});
        }
    }
    cout << sz(ans) << endl;
    for (auto [u, v] : ans) cout << u+1 << " " << v+1 << endl;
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
