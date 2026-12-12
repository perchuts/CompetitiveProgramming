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
const int mod = (119<<23)+1;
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
    if ((*max_element(all(a))) == 0) {
        int ans = 1;
        for (int i = 0; i < n-1; ++i) ans = 2 * ans % mod;
        cout << ans << endl;
        return;
    }
    map<int, ii> rp, rs;
    int S = 0, ptr = 0, lx = 0;
    while (ptr < n) {
        if (a[ptr] == 0) ptr++;
        else {
            rp[S] = {lx, ptr-1};
            S += a[ptr];
            lx = ptr++;
        }
    }
    rp[S] = {lx, n-1};
    S = 0, ptr = n-1; int rx = n-1;
    while (~ptr) {
        if (a[ptr] == 0) ptr--;
        else {
            rs[S] = {ptr+1, rx};
            S += a[ptr];
            rx = ptr--;
        }
    }
    rs[S] = {0, rx};
    vector<int> fat(n+1, 1), ifat(n+1);
    for (int i = 1; i <= n; ++i) fat[i] = i * fat[i-1] % mod;
    auto fexp = [&] (int b, int e) {
        int r = 1;
        while (e) {
            if (e & 1) r = r * b % mod;
            e /= 2, b = b * b % mod;
        }
        return r;
    };
    ifat.back() = fexp(fat.back(), mod-2);
    for (int i = n-1; ~i; --i) ifat[i] = (i+1) * ifat[i+1] % mod;
    auto ncr = [&] (int a, int b) {
        if (b > a or b < 0) return 0LL;
        return fat[a] * ifat[b] % mod * ifat[a-b] % mod;
    };
    int acum = 1;
    for (auto [val, intr] : rp) {
        if (rs.count(val) == 0) continue;
        auto [l1, r1] = intr;
        auto [l2, r2] = rs[val];
        if (r1 == -1 or l2 == n) continue;
        int ways = 0, t1 = r1-l1+1, t2 = r2-l2+1;
        if (r1 >= l2) {
            if (t1 == t2 and l1 == l2-1) {
                for (int i = 1; i <= t1; ++i) {
                    ways = (ways + ncr(t1+1, 2*i)) % mod;
                }
            }
        } else {
            for (int i = 1; i <= min(t1, t2); ++i) {
                ways = (ways + ncr(t1, i) * ncr(t2, i)) % mod;
            }
        }
        int my = acum * ways % mod;
        acum = (acum + my) % mod;
    }
    cout << acum << endl;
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
