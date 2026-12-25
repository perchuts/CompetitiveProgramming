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
    int pos = 0, neg = 0;
    for (auto& x : a) cin >> x, pos += (x > 0), neg += (x < 0);
    if (pos+neg == 0) {
        cout << 0 << endl;
        return;
    }
    int mxp = 0, mxn = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] > 0) ckmax(mxp, a[i]);
        if (a[i] < 0) ckmax(mxn, -a[i]);
    }
    vector<ii> ans;
    auto apply = [&] (int i, int j) {
        ans.pb({i, j});
        a[i] += a[j];
    };
    if (!(mxp >= mxn and neg + n - 1 <= 31) and !(mxn >= mxp and pos + n - 1 <= 31)) {
        int p = -1;
        for (int i = 0; i < n; ++i) {
            if (a[i] < 0 and neg > pos and (p == -1 or a[i] < a[pos])) p = i;
            if (a[i] > 0 and pos > neg and (p == -1 or a[i] > a[pos])) p = i;
        }
        for (int i = 0; i < 5; ++i) apply(p, p);
    }
    int id = -1;
    for (int i = 0; i < n; ++i) {
        if (a[i] == 0) continue;
        if (id == -1) { id = i; continue; }
        int t1 = (a[id] < 0 ? neg : pos), t2 = (a[i] < 0 ? neg : pos);
        if (pair(abs(a[i]), t2) > pair(abs(a[id]), t1)) id = i;
    }
    if (a[id] <= 0) {
        for (int i = 0; i < n; ++i) {
            if (a[i] > 0) apply(i, id);
        }
        for (int i = n-2; i >= 0; --i) apply(i, i+1);
    } else {
        for (int i = 0; i < n; ++i) {
            if (a[i] < 0) apply(i, id);
        }
        for (int i = 1; i < n; ++i) apply(i, i-1);
    }
    cout << sz(ans) << endl;
    for (auto [x, y] : ans) cout << x+1 << " " << y+1 << endl;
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
