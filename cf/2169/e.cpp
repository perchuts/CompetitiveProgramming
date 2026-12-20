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
    string a, b; cin >> a >> b;
    int q; cin >> q;
    vector<int> f(n), internal(n);
    f[0] = (a[0] == '1');
    for (int i = 1; i < n; ++i) f[i] = (a[i] == '1') + f[i-1];
    for (int i = 0; i < n; ++i) {
        int l = 0, r = n-1;
        if (i) internal[i] = internal[i-1];
        if (a[i] == '0') {
            bool ok = ((i != l and b[i-1] == '1') or (l <= i-2 and a[i-2] == '0'));
            ok &= ((i != r and b[i+1] == '1') or (i+2 <= r and a[i+2] == '0'));
            internal[i] += ok;
        }
    }
    while (q--) {
        int l, r; cin >> l >> r; --l, --r;
        int ans = f[r] - (l ? f[l-1] : 0);
        auto check = [&] (int i) {
            if (a[i] == '1') return;
            bool ok = ((i != l and b[i-1] == '1') or (l <= i-2 and a[i-2] == '0'));
            ok &= ((i != r and b[i+1] == '1') or (i+2 <= r and a[i+2] == '0'));
            if (ok) ans++;
        };
        if (r-l+1 <= 4) {
            for (int i = l; i <= r; ++i) check(i);
        } else {
            ans += internal[r-2] - internal[l+1];
            check(l), check(l+1), check(r), check(r-1);
        }
        cout << ans << endl;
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
