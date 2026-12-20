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
    set<ii> active;
    for (int i = 0; i < n; ++i) active.insert({i, a[i]});
    set<int> good;
    for (int i = 0; i < n-1; ++i) {
        if (abs(a[i]-a[i+1]) == 1) good.insert(i);
    }
    while (!good.empty()) {
        cout << "good: ";
        for (auto x : good) cout << x << " ";
        cout << endl;
        cout << "active: ";
        for (auto [x, y] : active) cout << x << " ";
        cout << endl;
        auto id = *prev(end(good));
        cout << "got: " << id << endl;
        good.erase(id);
        int nval = a[id];
        {
            auto it = active.lower_bound({id, -1});
            if (it != begin(active)) {
                auto [p1, v1] = *it;
                auto [p2, v2] = *prev(it);
                if (abs(v1-v2) == 1) good.erase(p2);
            }
            active.erase(it);
        }
        {
            auto it = active.lower_bound({id+1, -1});
            if (it != prev(end(active))) {
                auto [p1, v1] = *it;
                auto [p2, v2] = *next(it);
                if (abs(v1-v2) == 1) good.erase(p1);
            }
            ckmin(nval, a[it->first]);
            active.erase(it);
        }
        active.insert({id, nval});
        {
            auto it = active.lower_bound({id, -1});
            if (it != begin(active)) {
                auto [p1, v1] = *it;
                auto [p2, v2] = *prev(it);
                if (abs(v1-v2) == 1) good.insert(p2);
            }
        }
        {
            auto it = active.lower_bound({id, -1});
            if (it != prev(end(active))) {
                auto [p1, v1] = *it;
                auto [p2, v2] = *next(it);
                if (abs(v1-v2) == 1) good.insert(p1);
            }
        }
    }
    if (sz(active) == 1 and (*begin(active)).second == 0) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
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
