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
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    int q; cin >> q;
    vector<array<int, 3>> ops(q);
    vector<vector<iii>> intr(n+1, {{0, q, 0}});
    vector<int> c(n+1);
    // do a[i] - a[i-1]
    for (int i = 0; i < q; ++i) {
        auto& x = ops[i];
        cin >> x[0] >> x[1] >> x[2], --x[0], --x[1];
        c[x[0]] += x[2];
        c[x[1]+1] -= x[2];
        {
            auto [lx, rx, vx] = intr[x[0]].back();
            intr[x[0]].pop_back();
            intr[x[0]].pb({lx, i, vx});
            intr[x[0]].pb({i+1, q, c[x[0]]});
        }
        {
            auto [lx, rx, vx] = intr[x[1]+1].back();
            intr[x[1]+1].pop_back();
            intr[x[1]+1].pb({lx, i, vx});
            intr[x[1]+1].pb({i+1, q, c[x[1]+1]});
        }
    }
    set<int> alive;
    for (int i = 0; i <= q; ++i) alive.insert(i);
    vector<int> d(n);
    for (int i = 0; i < n; ++i) {
        int opt = 1e18;
        for (auto [lx, rx, val] : intr[i]) {
            auto it = alive.lower_bound(lx);
            if (it != end(alive) and (*it) <= rx) ckmin(opt, val);
        }
        d[i] = opt;
        for (auto [lx, rx, val] : intr[i]) {
            if (val == opt) continue;
            while (true) {
                auto it = alive.lower_bound(lx);
                if (it == end(alive) or (*it) > rx) break;
                alive.erase(*it);
            }
        }
    }
    int S = 0;
    for (int i = 0; i < n; ++i) {
        S += d[i];
        cout << a[i] + S << " ";
    }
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
