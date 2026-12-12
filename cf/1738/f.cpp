#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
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
    vector<int> d(n);
    for (auto& x : d) cin >> x;
    auto ask = [&] (int x) {
        cout << "? " << x+1 << endl;
        int y; cin >> y; --y;
        return y;
    };
    vector<int> ord(n); iota(all(ord), 0); sort(all(ord), [&] (int x, int y) { return d[x] > d[y]; });
    vector<int> par(n), lvl(n, 1); iota(all(par), 0);
    auto findp = [&] (auto&& self, int u) -> int { return par[u] = (par[u] == u ? u : self(self, par[u])); };
    auto unite = [&] (int u, int v) {
        u = findp(findp, u), v = findp(findp, v);
        if (u == v) return;
        if (lvl[u] < lvl[v]) swap(u, v);
        par[v] = u;
        lvl[u] += lvl[v];
    };
    for (auto u : ord) {
        if (lvl[findp(findp, u)] > 1) continue;
        for (int i = 0; i < d[u]; ++i) {
            int x = ask(u);
            bool ok = lvl[findp(findp, x)] == 1;
            unite(u, x);
            if (!ok) break;
        }
    }
    cout << "! ";
    for (int i = 0; i < n; ++i) cout << findp(findp, i)+1 << " ";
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
