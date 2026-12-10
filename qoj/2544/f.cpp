#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll
//#define gato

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

int solve(int n, int x, vector<int> A) {
    auto conv = [&] (vector<int> a, vector<int> b) {
        int N = sz(a), M = sz(b);
        vector<int> c(N+M-1);
        c[0] = a[0] + b[0];
        int p1 = 0, p2 = 0;
        for (int i = 1; i < N+M-1; ++i) {
            c[i] = c[i-1];
            if (p1 == N-1) c[i] += b[p2+1] - b[p2], p2++;
            else if (p2 == M-1) c[i] += a[p1+1] - a[p1], p1++;
            else {
                if (a[p1+1] - a[p1] <= b[p2+1] - b[p2]) c[i] += a[p1+1] - a[p1], p1++;
                else c[i] += b[p2+1] - b[p2], p2++;
            }
        }
        return c;
    };
    vector<vector<int>> caras(5, vector<int>(1));
    for (int i = 0; i < n; ++i) {
        int k = A[i];
        int r = (5 - (k % 5)) % 5;
        k += r;
        caras[r].pb(k);
    }
    for (int i = 1; i < 5; ++i) {
        sort(all(caras[i])); 
        for (int j = 1; j < sz(caras[i]); ++j) caras[i][j] += caras[i][j-1];
    }
    int lim = 4*n;
    vector<int> P(lim+1, 1e18), O(lim+1, 1e18);
    for (int r = 0; r < 2; ++r) {
        vector<int> zz;
        for (int i = r; i < sz(caras[2]); i += 2) zz.pb(caras[2][i] - caras[2][r]);
        if (zz.empty()) continue;
        auto v = conv(zz, caras[4]);
        for (int i = 0; i < sz(v); ++i) ckmin(P[4*i+2*r], v[i] + caras[2][r]);
    }
    for (int r = 0; r < 3; ++r) {
        vector<int> zz;
        for (int i = r; i < sz(caras[1]); i += 3) zz.pb(caras[1][i] - caras[1][r]);
        if (zz.empty()) continue;
        auto v = conv(zz, caras[3]);
        for (int i = 0; i < sz(v); ++i) ckmin(O[3*i+r], v[i] + caras[1][r]);
    }
    int base = x % 5; x -= base;
    vector<int> ordp(lim+1); iota(all(ordp), 0); sort(all(ordp), [&] (int i, int j) { return P[i] < P[j]; });
    vector<int> ordo(lim+1); iota(all(ordo), 0); sort(all(ordo), [&] (int i, int j) { return O[i] < O[j]; });
    set<int> S;
    for (int i = 0; i <= lim; ++i) S.insert(i);
    int opt = 0, ptr = lim;
    for (auto i : ordp) {
        int cost = P[i];
        if (cost > x) break;
        while (ptr >= 0 and P[i] + O[ordo[ptr]] > x) S.erase(ordo[ptr--]);
        ckmax(opt, i + (*prev(end(S))));

    }
    // if you select some subset of products, you must ensure that:
    //
    // sum(a[i]) <= x
    // i would really like to keep 1-coin changes.
    // you obtain: min ( sum(a[i] % 5), x - sum(a[i]) )
    return opt+base;
}

int brute(int n, int x, vector<int> a) {
    int ans = 0;
    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        int k = a[i];
        int r = (5 - (k % 5)) % 5;
        b[i] = r;
        a[i] += r;
    }
    int base = x % 5; x -= base;
    for (int i = 0; i < (1 << n); ++i) {
        int tot = 0, cost = 0;
        for (int j = 0; j < n; ++j) {
            if (i >> j & 1) {
                tot += b[j], cost += a[j];
            }
        }
        if (cost <= x) ckmax(ans, tot);
    }
    return ans+base;
}

int32_t main() {_
#ifndef gato
    int n, x; cin >> n >> x;
    vector<int> a(n);
    for (auto& y : a) cin >> y;
    cout << solve(n, x, a) << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 15), x = rnd(1, 100);
        vector<int> a(n);
        for (auto& y : a) y = rnd(1, x + 5);
        int my = solve(n, x, a), ans = brute(n, x, a);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << " " << x << endl;
            for (auto y : a) cout << y << " ";
            cout << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
