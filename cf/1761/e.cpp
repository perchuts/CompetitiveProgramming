#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);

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
    vector<string> adj(n);
    for (auto& x : adj) cin >> x;
    vector<vector<int>> g(n);
    vector<int> par(n), lvl(n);
    auto findp = [&] (auto&& self, int u) -> int {
        return par[u] = (par[u] == u ? u : self(self, par[u]));
    };
    auto unite = [&] (int u, int v) {
        u = findp(findp, u), v = findp(findp, v);
        if (u == v) return;
        if (lvl[u] < lvl[v]) swap(u, v);
        par[v] = u;
        lvl[u] += lvl[v];
    };
    vector<int> comps, comp(n);
    auto process = [&] () {
        comps.clear();
        for (int i = 0; i < n; ++i) g[i].clear(), comp[i] = 0;
        iota(all(par), 0);
        lvl = vector<int>(n, 1);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (adj[i][j] == '1') g[i].pb(j), g[j].pb(i), unite(i, j);
            }
        }
        for (int i = 0; i < n; ++i) {
            comp[findp(findp, i)] += sz(g[i]);
            if (findp(findp, i) == i) comps.pb(i);
        }
    };
    process();
    if (lvl[findp(findp, 0)] == n) {
        cout << 0 << endl;
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (sz(g[i]) == 0) {
            cout << 1 << endl;
            cout << i+1 << endl;
            return;
        }
    }
    bool ok = 1;
    for (auto c : comps) ok &= (comp[c] == lvl[c] * (lvl[c]-1));
    if (sz(comps) == 2 and ok) {
            if (lvl[comps[0]] < lvl[comps[1]]) swap(comps[0], comps[1]);
            vector<int> ans;
            for (int i = 0; i < n; ++i) {
                if (findp(findp, i) == comps[1]) ans.pb(i);
            }
            cout << sz(ans) << endl;
            for (auto x : ans) cout << x+1 << " ";
            cout << endl;
            return;
    }
    vector<int> ans;
    if (ok) {
        ans.pb(0);
        for (int i = 1; i < n; ++i) adj[i][0] = adj[0][i] = (adj[i][0] == '1' ? '0' : '1');
        process();
        for (int i = 0; i < n; ++i) {
            if (sz(g[i]) == 0) {
                cout << 2 << endl;
                cout << 1 << " " << i+1 << endl;
                return;
            }
        }
    }
    int choice = -1;
    for (auto c : comps) {
        if (comp[c] != (lvl[c]-1)*lvl[c]) choice = c;
    }
    assert(choice != -1);
    for (int i = 0; i < n; ++i) {
        if (findp(findp, i) == choice) { choice = i; break; }
    }
    for (int i = 0; i < n; ++i) {
        if (i != choice) adj[i][choice] = adj[choice][i] = (adj[i][choice] == '1' ? '0' : '1');
    }
    process();
    if (lvl[findp(findp, 0)] == n) ans.pb(choice);
    else {
        for (int i = 0; i < n; ++i) {
            if (findp(findp, i) != findp(findp, choice)) { ans.pb(i); break; }
        }
    }
    cout << sz(ans) << endl;
    for (auto x : ans) cout << x+1 << " ";
    cout << endl;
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
