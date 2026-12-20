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
    vector<int> cnt(2*n+3), up(2*n+3), down(2*n+3);
    cnt[n]++;
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        cnt[x+n]++;
    }
    const int N = 2*n + 5;
    vector<int> fat(N, 1), ifat(N);
    for (int i = 1; i < N; ++i) fat[i] = i * fat[i-1] % mod;
    auto fexp = [&] (int b, int e) {
        int ans = 1;
        while (e) {
            if (e & 1) ans = ans * b % mod;
            e /= 2, b = b * b % mod;
        }
        return ans;
    };
    ifat[N-1] = fexp(fat[N-1], mod-2);
    for (int i = N-2; ~i; --i) ifat[i] = (i+1) * ifat[i+1] % mod;
    auto ncr = [&] (int a, int b) {
        if (a < b or b < 0) return 0LL;
        return fat[a] * ifat[b] % mod * ifat[a-b] % mod;
    };
    int ans = 0;
    for (int finish = -n; finish <= n; ++finish) {
        if (cnt[finish+n] == 0) continue;
        bool ok = 1;
        for (int i = n; i >= -n; --i) {
            up[i+n] = cnt[i+1+n] - ((i+1) == 0) - down[i+2+n];
            down[i+n] = cnt[i+n]  - (i == finish) - up[i+n];
            // sps. i know up[i+k], down[i+k]. how to know up[i], down[i]?
            // definitions:
            // up[i-1] + down[i+1] = cnt[i] - [i == 0]
            // up[i] + down[i] + [i == finish] = cnt[i]
            // conclusions:
            // up[i] = cnt[i+1] - [(i+1) == 0] - down[i+2]
            // down[i] = cnt[i] - [i == finish] - up[i]
            ok &= min(up[i+n], down[i+n]) >= 0;
        }
        if (!ok) continue;
        for (int i = n; i >= -n; --i) {
            int in = down[i+1+n] + (i == -n ? 0 : up[i-1+n]);
            int out = up[i+n] + down[i+n];
            ok &= (in+(i==0) == out+(i==finish));
        }
        if (!ok) continue;
        int ways = 1;
        for (int i = n; i >= -n; --i) {
            if (cnt[i+n] == 0) continue;
            if (i == finish) ways = ways * ncr(up[i+n]+down[i+n], up[i+n]) % mod;
            else if (i < finish) ways = ways * ncr(up[i+n]+down[i+n]-1, down[i+n]) % mod;
            else ways = ways * ncr(up[i+n]+down[i+n]-1, up[i+n]) % mod;
        }
        ans = (ans + ways) % mod;
    }
    cout << ans << endl;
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
