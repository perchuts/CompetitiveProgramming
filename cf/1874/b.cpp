#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);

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

int dp[256][1<<16];

void solve() {
    int a, b, c, d, m; cin >> a >> b >> c >> d >> m;
    vector<int> m1(8), m2(4);
    for (int i = 0; i < 30; ++i) m1[4*(m>>i&1) + 2*(b>>i&1) + (a>>i&1)] += (1 << i), m2[2*(d>>i&1) + (c>>i&1)] += (1 << i);
    int msk = 0, want = 0;
    for (int i = 0; i < 8; ++i) {
        if (m1[i] == 0) continue;
        msk += (1 << i);
        int pos = -1;
        for (int j = 0; j < 4; ++j) if ((m1[i] & m2[j]) == m1[i]) pos = j;
        if (pos == -1) {
            cout << -1 << endl;
            return;
        }
        want += (pos << (2*i));
    }
    cout << dp[msk][want] << endl;
}

int32_t main() {_
    memset(dp, -1, sizeof(dp));
    vector<int> vals(8);
    for (int m = 1; m < 256; ++m) {
        int v = 0;
        vector<int> alive;
        for (int i = 0; i < 8; ++i) if (m >> i & 1) v += ((i&3) << (2*i)), alive.pb(i);
        queue<int> q;
        q.push(v);
        dp[m][v] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto i : alive) vals[i] = (u >> (2*i)) & 3;
            {
                int v = 0;
                for (auto i : alive) {
                    int nv = (vals[i] & 1) & (vals[i] >> 1 & 1);
                    v += ((nv + (vals[i] & 2)) << (2*i));
                }
                if (dp[m][v] == -1) dp[m][v] = 1 + dp[m][u], q.push(v);
            }
            {
                int v = 0;
                for (auto i : alive) {
                    int nv = (vals[i] & 1) | (vals[i] >> 1 & 1);
                    v += ((nv + (vals[i] & 2)) << (2*i));
                }
                if (dp[m][v] == -1) dp[m][v] = 1 + dp[m][u], q.push(v);
            }
            {
                int v = 0;
                for (auto i : alive) {
                    int nv = (vals[i] & 1) ^ (vals[i] >> 1 & 1);
                    v += (((vals[i] & 1) + 2 * nv) << (2*i));
                }
                if (dp[m][v] == -1) dp[m][v] = 1 + dp[m][u], q.push(v);
            }
            {
                int v = 0;
                for (auto i : alive) {
                    int nv = (i >= 4) ^ (vals[i] >> 1 & 1);
                    v += (((vals[i] & 1) + 2 * nv) << (2*i));
                }
                if (dp[m][v] == -1) dp[m][v] = 1 + dp[m][u], q.push(v);
            }
        }
    }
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
