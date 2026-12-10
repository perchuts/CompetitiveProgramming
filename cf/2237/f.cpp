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
    int n, m; cin >> n >> m;
    vector<int> a(n), foi(n+m), cur_opt(n+m, -inf);
    for (auto& x : a) cin >> x;
    int shift = n-1;
    vector<vector<int>> pos(n+m);
    for (int i = n-1; ~i; --i) pos[shift+a[i]-i].pb(i);
    vector<array<int, 4>> dp(n+1);
    dp[0] = {-inf, 0, -inf, -inf};
    for (int i = 1; i <= n; ++i) {
        int z = shift+a[i-1]-i+1, cnt = 0;
        foi[z]++, dp[i] = dp[i-1];
        ckmax(cur_opt[z], max({dp[i-1][2], dp[i-1][3]}) - foi[z] + 1);
        ckmax(dp[i][0], cur_opt[z] + foi[z]);
        if (i >= a[i-1]) ckmax(dp[i][1], max({dp[i-a[i-1]][1], dp[i-a[i-1]][2], dp[i-a[i-1]][3], dp[i-a[i-1]][0]}) + foi[z]);
        for (auto j : pos[shift+m-i+1]) ckmax(dp[i][2], ++cnt + max(dp[j][2], dp[j][3]));
        if (i >= m) ckmax(dp[i][3], max({dp[i-m][0], dp[i-m][1], dp[i-m][2], dp[i-m][3]}) + foi[shift+m-i+1]);
    }
    cout << n-max(dp[n][2], dp[n][3]) << endl;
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
