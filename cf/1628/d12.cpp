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
    int n, m, k; cin >> n >> m >> k;
    m = n-m;
    auto fexp = [&] (int b, int e) {
        int ans = 1;
        while (e) {
            if (e & 1) ans = ans * b % mod;
            e /= 2, b = b * b % mod;
        }
        return ans;
    };
    vector w(n+1, vector(m+1, 0LL));
    int inv2 = (mod+1)/2;
    for (int i = 1; i <= n; ++i) w[i][0] = i;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            w[i][j] = (w[i-1][j] + w[i-1][j-1]) * inv2 % mod;
        }
    }
    vector<int> pw(n+1, 1), pwi(n+1, 1);
    for (int i = 1; i <= n; ++i) pw[i] = 2*pw[i-1] % mod, pwi[i] = (mod+1)/2 * pwi[i-1] % mod;
    vector<vector<int>> ncr(n+1, vector<int>(n+1));
    for (int i = 0; i <= n; ++i) for (int j = 0; j <= i; ++j) {
        if (j == 0 or j == i) ncr[i][j] = 1;
        else ncr[i][j] = (ncr[i-1][j] + ncr[i-1][j-1]) % mod;
    }
    vector<vector<int>> w2(n+1, vector<int>(m+1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= min(i, m); ++j) {
            for (int step = j; step < i; ++step) {
                w2[i][j] = (w2[i][j] + ncr[step-1][j-1] * (i-step) % mod * pwi[step]) % mod;
            }
        }
    }
    w[n][m] = (k*w[n][m] + mod) % mod;
    if (m == 0) {
        cout << (n*k) % mod << endl;
        return;
    }
    int ans = 0;
    for (int step = m; step < n; ++step) {
        ans = (ans + ncr[step-1][m-1] * (n-step) % mod * pwi[step]) % mod;
    }
    ans = ans * k % mod;
    cout << ans << endl;
    //cout << w[n][m] << endl;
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
