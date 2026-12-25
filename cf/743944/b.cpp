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
    vector<int> a(n);
    map<int, int> mp;
    for (auto& x : a) cin >> x, mp[x]++;
    set<ii> forb;
    map<ii, int> tot;
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v; 
        forb.insert({u, v});
        forb.insert({v, u});
    }
    for (int i = 0; i < n; ++i) forb.insert({a[i], a[i]});
    vector<vector<int>> qtds(n+1);
    vector<int> vals;
    for (auto [x, y] : mp) qtds[y].pb(x), vals.pb(y);
    sort(all(vals)), vals.erase(unique(all(vals)), end(vals));
    for (int i = 1; i <= n; ++i) reverse(all(qtds[i]));
    int ans = 0;
    for (int i = 0; i < sz(vals); ++i) {
        for (int j = i; j < sz(vals); ++j) {
            int q1 = vals[i], q2 = vals[j], optimal = 0;
            for (auto id : qtds[q1]) {
                int k = 0;
                while (k < sz(qtds[q2]) and forb.find({qtds[q2][k], id}) != end(forb)) k++;
                if (k != sz(qtds[q2])) ckmax(optimal, id + qtds[q2][k]);
                if (k == 0) break;
            }
            ckmax(ans, (q1+q2)*optimal);
        }
    }
    cout << ans << endl;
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
