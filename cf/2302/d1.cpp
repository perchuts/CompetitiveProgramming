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
    vector<int> b(n-2);
    for (auto& x : b) cin >> x;
    auto ps = b;
    for (int i = 1; i < n-2; ++i) ps[i] += ps[i-1];
    vector<int> z(n);
    z[2] = b[0];
    for (int i = 3; i < n; ++i) z[i] = z[i-1] + ps[i-2];
    auto test = [&] (int p0) {
        vector<int> pshift(n);
        pshift[0] = p0;
        int mn = min(p0, 0LL);
        for (int i = 2; i < n; ++i) pshift[i] = z[i] - (i-1)*p0, ckmin(mn, pshift[i]);
        vector<int> mark(n);
        for (auto& x : pshift) {
            x -= mn;
            if (n <= x or mark[x]) return vector<int>(1, -1);
            mark[x] = 1;
        }
        return pshift;
    };
    int k = (z[n-1]-n)/(n-2);
    for (int i = k; i < (z[n-1]+n+n-3)/(n-2); ++i) {
        auto v = test(i);
        if (v[0] != -1) {
            for (auto x : v) cout << x+1 << " ";
            cout << endl;
            return;
        }
    }
    // v[i] - v[1] = z[i] - (i-1) * p0
    // -n < z[i] - (i-1) * p0
    // z[i] - (i-1) * p0 < n
    // (z[i] - n)/(i-1) < p0
    // (z[i] - n)/(i-1) < p0 < (z[i] + n)/(i-1)
    // -n/(n-2) -> n/(n-2)
    cout << -1 << endl;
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
