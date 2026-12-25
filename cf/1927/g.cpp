#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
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

int solve(int n, vector<int> a) {
    a.pb(0);
    vector dp(n+2, vector(n+2, n)), mx = dp;
    for (int l = 1; l <= n; ++l) for (int r = l; r <= n; ++r) {
        if (l == r) mx[l][r] = l + a[l-1];
        else mx[l][r] = max(mx[l][r-1], r + a[r-1]);
        ckmin(mx[l][r], n+1);
    }
    dp[1][a[0]+1] = 0;
    for (int start = 1; start <= n; ++start) {
        for (int cover = 1; cover <= n+1; ++cover) {
            // need to cover start 
            // lets use our cover!
            ckmin(dp[cover][mx[start+1][cover]], dp[start][cover]+1);
            // lets use some right endpoint!
            for (int rp = cover; rp <= n; ++rp) {
                if (start < rp - a[rp-1] + 1) continue;
                ckmin(dp[rp+1][max(min(n+1, a[rp]+rp+1), mx[start][rp-1])], dp[start][cover]+1);
            }
            //cout << dp[start][cover] << " \n"[cover==n+1];
        }
    }
    return *min_element(all(dp[n+1]));
}

int brute(int n, vector<int> a) {
    vector<int> pot(n+1, 1);
    for (int i = 1; i <= n; ++i) pot[i] = 3*pot[i-1];
    vector<int> mark(n+1);
    int ans = n;
    for (int i = 1; i < pot[n]; ++i) {
        int used = n;
        for (int j = 0; j < n; ++j) {
            int m = (i/pot[j])%3;
            if (m == 0) used--;
            if (m == 1) mark[max(0, j - a[j] + 1)]++, mark[j+1]--;
            if (m == 2) mark[j]++, mark[min(n, j + a[j])]--;
        }
        int ps = 0, ok = 1;
        for (int j = 0; j < n; ++j) {
            ps += mark[j];
            mark[j] = 0;
            ok &= (ps != 0);
        }
        if (ok) ckmin(ans, used);
    }
    return ans;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        cout << solve(n, a) << endl;
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 10);
        vector<int> a(n);
        for (auto& x : a) x = rnd(1, min(n, 4));
        int my = solve(n, a), ans = brute(n, a);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto x : a) cout << x << " ";
            cout << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
