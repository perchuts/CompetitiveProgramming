#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
//#define endl '\n'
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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

int solve(int n, vector<int> a) {
    vector<int> lx(n, -1), rx(n);
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (lx[a[i]] == -1) lx[a[i]] = i;
        rx[a[i]] = i;
    }
    vector<int> b;
    for (int i = 0; i < n; ++i) {
        if (i != lx[a[i]] and i != rx[a[i]]) ans++;
        else b.pb(a[i]);
    }
    int m = b.size();
    for (int i = 0; i < n; ++i) lx[i] = -1;
    for (int i = 0; i < m; ++i) {
        if (lx[b[i]] == -1) lx[b[i]] = i;
        rx[b[i]] = i;
    }
    int i = 0;
    while (i != m) {
        if (rx[b[i]] == i) { i++; continue; }
        int start = i, chain = 0;
        while (i != m) {
            chain++;
            int l = lx[b[i]], r = rx[b[i]];
            //cout << l << " " << r << endl;
            int opt = r, pos = -1;
            for (int j = l; j <= r; ++j) {
                if (ckmax(opt, rx[b[j]])) pos = j;
            }
            if (opt == r) break;
            i = pos;
        }
        //cout << "end" << endl;
        int ed = rx[b[i]];
        ans += ed-start+1 - (chain+1);
        i = rx[b[i]]+1;
    }
    return ans;
}

int brute(int n, vector<int> a) {
    vector<int> dp(1<<n);
    int ans = 0;
    dp[0] = 1;
    for (int i = 0; i < (1 << n); ++i) {
        if (dp[i] == 0) continue;
        ckmax(ans, __builtin_popcount(i));
        for (int j = 0; j < n; ++j) {
            if (i >> j & 1) continue;
            for (int l = j+2; l < n; ++l) {
                if (i >> l & 1) continue;
                if (a[j] != a[l]) continue;
                for (int k = j + 1; k < l; ++k) {
                    dp[i|(1<<k)] = 1;
                }
            }
        }
    }
    return ans;
}

int32_t main() {_
#ifndef gato
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x, --x;
    cout << solve(n, a) << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(10, 10);
        vector<int> a(n);
        for (auto& x : a) x = rnd(0, 4);
        int my = solve(n, a), ans = brute(n, a);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto x : a) cout << x+1 << " ";
            cout << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
