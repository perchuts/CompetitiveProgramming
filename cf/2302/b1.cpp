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
    int n, k; cin >> n >> k;
    vector<int> a(n);
    map<int, int> qtd;
    for (int i = 0; i < n; ++i) {
        int x, y; cin >> x >> y;
        a[i] = x + y;
        qtd[a[i]]++;
    }
    int lb = max(0LL, a[n-1] - a[0]);
    if (lb == 0) {
        cout << 0 << endl;
        return;
    }
    for (int i = 1; i < lb; ++i) {
        if (qtd[a[0]+i] <= k) {
            cout << -1 << endl;
            return;
        }
    }
    map<int, int> opt;
    vector<int> dp(n, -1);
    opt[a[0]] = 0;
    map<int, int> occ;
    bool ok = 1;
    for (int i = 1; i < n; ++i) {
        occ[a[i]]++;
        if (a[i] <= a[0] or a[n-1]-1 <= a[i]) continue;
        if (!opt.count(a[i]-1)) continue;
        dp[i] = opt[a[i]-1] + occ[a[i]] - 1;
        if (qtd[a[i]+1] - occ[a[i]+1] <= k - dp[i]) {
            ok = 0;
            break;
        }
        if (!opt.count(a[i])) opt[a[i]] = dp[i] - occ[a[i]+1];
        else ckmin(opt[a[i]], dp[i] - occ[a[i]+1]);
    }
    cout << (ok ? lb : -1) << endl;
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
