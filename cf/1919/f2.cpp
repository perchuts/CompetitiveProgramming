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
    int n, q; cin >> n >> q;
    vector<int> a(n), b(n), c(n-1);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    for (auto& x : c) cin >> x;
    using T = array<array<int, 2>, 2>;
    vector<T> seg(4*n);
    auto merge = [&] (T esq, T dir, int lig) {
        T res;
        res[0][0] = res[0][1] = res[1][0] = res[1][1] = 1e18;
        for (int i = 0; i < 16; ++i) {
            int l1 = i & 1, r1 = (i >> 1 & 1), l2 = (i >> 2 & 1), r2 = (i >> 3 & 1);
            ckmin(res[l1][r2], esq[l1][r1] + dir[l2][r2] + (r1 == 1 and l2 == 0 ? lig : 0));
        }
        return res;
    };
    auto build = [&] (auto&& self, int i, int l, int r) {
        if (l == r) {
            seg[i][0][0] = a[l];
            seg[i][1][1] = b[l];
            seg[i][0][1] = seg[i][1][0] = 1e18;
            return;
        }
        int md = (l+r)/2;
        self(self, 2*i, l, md);
        self(self, 2*i+1, md+1, r);
        seg[i] = merge(seg[2*i], seg[2*i+1], c[md]);
    };
    build(build, 1, 0, n-1);
    auto upd = [&] (auto&& self, int i, int l, int r, int x) -> void {
        if (l == r) {
            seg[i][0][0] = a[l];
            seg[i][1][1] = b[l];
            seg[i][0][1] = seg[i][1][0] = 1e18;
            return;
        }
        int md = (l+r)/2;
        if (x <= md) self(self, 2*i, l, md, x);
        else self(self, 2*i+1, md+1, r, x);
        seg[i] = merge(seg[2*i], seg[2*i+1], c[md]);
    };
    while (q--) {
        int i, x, y, z; cin >> i >> x >> y >> z; --i;
        a[i] = x;
        b[i] = y;
        if (i != n-1) c[i] = z;
        upd(upd, 1, 0, n-1, i);
        int r = min({seg[1][0][0], seg[1][0][1], seg[1][1][0], seg[1][1][1]});
        cout << r << endl;
    }
}

int32_t main() {_
#ifndef gato
    int t = 1; //cin >> t;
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
