#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
//#define gato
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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}
vector<int> solve(int n, int q, vector<int> a, vector<ii> qu) {
    vector<int> lz(4*n), seg(4*n, 3), mark(4*n), f(n);
    auto push = [&] (int i, int l, int r) {
        if (lz[i] == 0) return;
        mark[i] ^= 1;
        seg[i] = (seg[i] == 3 ? 3 : 3 - seg[i]);
        if (l != r) lz[2*i] ^= 1, lz[2*i+1] ^= 1;
        lz[i] = 0;
    };
    auto setar = [&] (auto&& self, int i, int l, int r, int x, int k) -> void {
        push(i, l, r);
        if (r < x or x < l) return;
        if (l == r) { seg[i] = k; mark[i] = 0; return; }
        int md = (l+r)/2;
        self(self, 2*i, l, md, x, k);
        self(self, 2*i+1, md+1, r, x, k);
        seg[i] = seg[2*i] | seg[2*i+1];
    };
    auto upd = [&] (auto&& self, int i, int l, int r, int x, int y) -> void {
        push(i, l, r);
        if (r < x or y < l or x > y) return;
        if (x <= l and r <= y) {
            lz[i] ^= 1;
            push(i, l, r);
            return;
        }
        int md = (l+r)/2;
        self(self, 2*i, l, md, x, y);
        self(self, 2*i+1, md+1, r, x, y);
        seg[i] = seg[2*i] | seg[2*i+1];
    };
    auto qq = [&] (auto&& self, int i, int l, int r, int x, int y, int want) -> int {
        push(i, l, r);
        if (x <= l and r <= y) {
            if (l == r) return ((seg[i]&want) ? l : l+1);
            int md = (l+r)/2;
            push(2*i, l, md), push(2*i+1, md+1, r);
            seg[i] = seg[2*i] | seg[2*i+1];
            if (seg[2*i]&want) return self(self, 2*i, l, md, x, y, want);
            return self(self, 2*i+1, md+1, r, x, y, want);
        }
        int md = (l+r)/2;
        push(2*i, l, md), push(2*i+1, md+1, r);
        seg[i] = seg[2*i] | seg[2*i+1];
        if (md < x) return self(self, 2*i+1, md+1, r, x, y, want);
        int z = self(self, 2*i+1, md+1, r, x, y, want);
        if (min(y, z) <= md) return z;
        return self(self, 2*i+1, md+1, r, x, y, want);
    };
    auto query = [&] (auto&& self, int i, int l, int r, int x) -> ii {
        push(i, l, r);
        if (l == r) return {seg[i], mark[i]};
        int md = (l+r)/2;
        push(2*i, l, md), push(2*i+1, md+1, r);
        seg[i] = seg[2*i] | seg[2*i+1];
        if (x <= md) return self(self, 2*i, l, md, x);
        return self(self, 2*i+1, md+1, r, x);
    };
    auto get = [&] (int i) {
        if (i < 0) return 0LL;
        int fl = f[i];
        auto [tipo, t] = query(query, 1, 0, n-1, i);
        if (t and tipo == 2) fl++;
        if (t and tipo == 1) fl--;
        return fl;
    };
    auto reset = [&] (int i) {
        int sq = (i ? get(i-1) : 0) + a[i];
        int z = sqrtl(sq);
        if (z*z + 2*z + 1 == sq + 1) setar(setar, 1, 0, n-1, i, 1);
        else if (z*z == sq) setar(setar, 1, 0, n-1, i, 2);
        else setar(setar, 1, 0, n-1, i, 3);
    };
    {
        int fl = 0;
        for (int i = 0; i < n; ++i) f[i] = fl = sqrtl(fl + a[i]), reset(i);
    }
    const int lim = 8;
    vector<int> ans;
    for (auto [i, x] : qu) {
        //cout << "upd: " << i << " " << x << endl;
        //cout << "bef: " << endl;
        //for (int j = 0; j < n; ++j) cout << get(j) << " \n"[j==n-1];
        //for (int j = 0; j < n; ++j) cout << query(query, 1, 0, n-1, j).first << " \n"[j==n-1];
        int fl = get(i-1), p = i+lim, orig = (p < n ? get(p-1) : 0);
        a[i] = x;
        for (int j = 0; j < min(n-i, lim); ++j) fl = f[i+j] = sqrtl(fl + a[i+j]), reset(i+j);
        //cout << "aft: " << endl;
        //for (int j = 0; j < n; ++j) cout << get(j) << " \n"[j==n-1];
        //for (int j = 0; j < n; ++j) cout << query(query, 1, 0, n-1, j).first << " \n"[j==n-1];
        //for (int j = 0; j < n; ++j) cout << query(query, 1, 0, n-1, j).second << " \n"[j==n-1];
        //if (p < n and orig != a[i]) cout << (orig < a[i]) + 1 << ' ' << qq(qq, 1, 0, n-1, p, n-1, (orig < a[i]) + 1)-1 << " ";
        if (p < n and orig != get(p-1)) upd(upd, 1, 0, n-1, p, qq(qq, 1, 0, n-1, p, n-1, (orig < get(p-1)) + 1)-1);
        ans.pb(get(n-1));
    }
    return ans;
}

vector<int> brute(int n, int q, vector<int> a, vector<ii> qu) {
    vector<int> ans;
    for (auto [i, x] : qu) {
        a[i] = x;
        int fl = 0;
        for (int i = 0; i < n; ++i) fl = sqrtl(a[i] + fl);
        ans.pb(fl);
    }
    return ans;
}

int32_t main() {_
#ifndef gato
    int t = 1; //cin >> t;
    while(t--) {
        int n, q; cin >> n >> q;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        vector<ii> qu(q);
        for (auto& [i, x] : qu) cin >> i >> x, --i;
        auto ans = solve(n, q, a, qu);
        for (auto x : ans) cout << x << endl;
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 30), q = rnd(1, 30);
        vector<int> a(n);
        for (auto& x : a) x = rnd(0, 10);
        vector<ii> qu(q);
        for (auto& [i, x] : qu) i = rnd(0, n-1), x = rnd(0, 10);
        auto my = solve(n, q, a, qu);
        auto ans = brute(n, q, a, qu);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << " " << q << endl;
            for (auto x : a) cout << x << " ";
            cout << endl;
            for (auto [i, x] : qu) cout << i+1 << " " << x << endl;
            cout << "Solve: ";
            for (auto x : my) cout << x << " ";
            cout << endl;
            cout << "Brute: ";
            for (auto x : ans) cout << x << " ";
            cout << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
