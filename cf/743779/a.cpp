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
    vector<int> a(n), b(m), c(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    for (auto& x : c) cin >> x;
    sort(rbegin(a), rend(a));
    vector<int> zz;
    for (int i = 0; i < m; ++i) if (c[i] == 0) zz.pb(b[i]);
    sort(all(zz));
    auto possible = [&] (int x) {
        multiset<int> m1;
        multiset<ii> m2;
        for (int i = 0; i < x; ++i) m1.insert(a[i]);
        for (int i = 0; i < m; ++i) {
            if (c[i] != 0) m2.insert({b[i], c[i]});
        }
        vector<int> foi;
        int ans = 0;
        while (!m1.empty()) {
            auto val = *begin(m1);
            m1.extract(val);
            if (!m2.empty() and (begin(m2)->first <= val)) {
                ckmax(val, begin(m2)->second);
                m1.insert(val);
                m2.extract(*begin(m2));
                ans++;
            } else {
                foi.pb(val);
            }
        }
        bool ok = 1;
        for (int i = 0; i < min(sz(zz), x); ++i) {
            ok &= (foi[i] >= zz[i]);
            if (foi[i] >= zz[i]) ans++;
        }
        return pair(ok, ans);
    };
    int l = 0, r = n, opt = 0;
    while (l <= r) {
        int md = l + (r-l+1)/2;
        if (possible(md).first) opt = md, l = md+1;
        else r = md-1;
    }
    cout << possible(opt).second << endl;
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
