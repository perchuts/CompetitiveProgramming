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
    vector<array<int, 4>> qq(q);
    for (auto& x : qq) {
        cin >> x[0] >> x[1];
        --x[1];
        if (x[0] == 0) cin >> x[2] >> x[3], --x[2];
    }
    vector<int> val(n+1);
    vector<array<int, 3>> seg(4*n);
    val[n] = -1;
    for (int i = 0; i < 4*n; ++i) seg[i][0] = inf, seg[i][1] = seg[i][2] = n;
    auto upd = [&] (auto&& self, int i, int l, int r, int x, int y, int k) -> void {
        if (r < x or y < l) return;
        if (x <= l and r <= y) {
            ckmin(seg[i][0], k);
            return;
        }
        int md = (l+r)/2;
        self(self, 2*i, l, md, x, y, k);
        self(self, 2*i+1, md+1, r, x, y, k);
    };
    int idq = -1;
    for (auto x : qq) {
        idq++;
        if (x[0] == 1 or x[3] == 1) continue;
        upd(upd, 1, 0, n-1, x[1], x[2], idq);
    }
    auto merge = [&] (array<int, 3> a, array<int, 3> b) {
        vector<int> vv = {a[1], a[2], b[1], b[2]};
        sort(all(vv), [&] (int x, int y) { return val[x] > val[y]; });
        array<int, 3> c = {0, vv[0], vv[1]};
        return c;
    };
    auto recover = [&] (auto&& self, int i, int l, int r, int z) -> void {
        if (l == r) {
            val[l] = min(seg[i][0], z);
            seg[i][1] = l;
            return;
        }
        int md = (l+r)/2;
        self(self, 2*i, l, md, min(z, seg[i][0]));
        self(self, 2*i+1, md+1, r, min(z, seg[i][0]));
        seg[i] = merge(seg[2*i], seg[2*i+1]);
    };
    recover(recover, 1, 0, n-1, inf);
    auto query = [&] (auto&& self, int i, int l, int r, int x, int y) -> array<int, 3> {
        if (r < x or y < l) return array<int, 3>{0, n, n};
        if (x <= l and r <= y) return seg[i];
        int md = (l+r)/2;
        return merge(self(self, 2*i, l, md, x, y), self(self, 2*i+1, md+1, r, x, y));
    };
    vector<int> foi(n, inf);
    for (int i = 0; i < q; ++i) {
        if (qq[i][0] == 1) {
            int j = qq[i][1];
            if (val[j] != inf) {
                cout << (val[j] < i ? "NO" : "N/A") << endl;
            } else {
                cout << (foi[j] < i ? "YES" : "N/A") << endl;
            }
        } else if (qq[i][3] == 1) {
            auto z = query(query, 1, 0, n-1, qq[i][1], qq[i][2]);
            if (val[z[1]] == inf and val[z[2]] != inf) ckmin(foi[z[1]], val[z[2]]);
        }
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
