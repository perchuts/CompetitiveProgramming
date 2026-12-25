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
    int n, m, k; cin >> n >> m >> k;
    set<int> alive;
    vector<vector<ii>> ev(n+1);
    for (int i = 0; i < m; ++i) {
        int l, r; cin >> l >> r;
        --l, --r;
        ev[l].pb({i, 1});
        ev[r+1].pb({i, 0});
    }
    int base = 0;
    vector<int> cnt1(m);
    map<ii, int> edg;
    for (int i = 0; i < n; ++i) {
        for (auto [id, type] : ev[i]) {
            if (type) alive.insert(id);
            else alive.erase(id);
        }
        if (sz(alive) == 0) base++;
        if (sz(alive) == 1) cnt1[*begin(alive)]++;
        if (sz(alive) == 2) edg[{*begin(alive), *next(begin(alive))}]++;
    }
    int opt = 0;
    for (auto [par, qt] : edg) {
        auto [i, j] = par;
        ckmax(opt, qt + cnt1[i] + cnt1[j]);
    }
    sort(rbegin(cnt1), rend(cnt1));
    ckmax(opt, cnt1[0] + (m == 1 ? 0 : cnt1[1]));
    cout << base+opt << endl;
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
