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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

int solve(int n, int m, vector<int>& a, vector<int>& b) {
    int g = 0;
    for (auto x : b) g = gcd(g, x);
    if (g == 1) {
        int ans = 0;
        for (auto x : a) ans += abs(x);
        return ans;
    }
    int ans = -1e18;
    for (int turn = 0; turn < 2; ++turn) {
        int cur = 0;
        for (int i = 0; i < g; ++i) {
            int qt = 0, opt = abs(a[i]);
            for (int j = i; j < n; j += g) {
                if (a[j] < 0) qt++;
                ckmin(opt, abs(a[j]));
                cur += abs(a[j]);
            }
            if ((qt & 1) == turn) cur -= 2*opt;
        }
        ckmax(ans, cur);
    }
    return ans;
}

int brute(int n, int m, vector<int>& a, vector<int>& b) {
    vector<int> can(1<<n);
    vector<vector<int>> ops(m, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        int msk = (1 << b[i]) - 1;
        for (int j = 0; j + b[i] <= n; ++j) {
            ops[i][j] = msk;
            msk <<= 1;
        }
    }
    can[0] = 1;
    int ans = -1e18;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        for (int j = 0; j < m; ++j) {
            for (int k = 0; k + b[j] <= n; ++k) if (can[i^ops[j][k]] == 0) {
                can[i^ops[j][k]] = 1;
                q.push(i^ops[j][k]);
            }
        }
        int val = 0;
        for (int j = 0; j < n; ++j) {
            if (i >> j & 1) val -= a[j];
            else val += a[j];
        }
        ckmax(ans, val);
    }
    return ans;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) {
        int n, m; cin >> n >> m;
        vector<int> a(n), b(m);
        for (auto& x : a) cin >> x;
        for (auto& x : b) cin >> x;
        cout << solve(n, m, a, b) << endl;
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(2, 13), m = 0;
        vector<int> a(n), b;
        for (auto& x : a) x = rnd(-20, 20);
        for (int i = 1; 2 * i <= n; ++i) if (rnd(0, 1)) b.pb(i), m++;
        if (m == 0) continue;
        int my = solve(n, m, a, b), ans = brute(n, m, a, b);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << " " << m << endl;
            for (auto x : a) cout << x << " ";
            cout << endl;
            for (auto x : b) cout << x << " ";
            cout << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
