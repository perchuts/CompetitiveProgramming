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
    string s, t; cin >> s >> t;
    if (s[0] != t[0]) {
        cout << -1 << endl; 
        return;
    }
    int l = 0, r = k, opt = k+1;
    vector prox(n, vector(26, n));
    for (int i = n-2; i >= 0; --i) prox[i] = prox[i+1], prox[i][s[i+1]-'a'] = i+1;
    vector<int> dp(n);
    auto possible = [&] (int lim) {
        dp[0] = 0;
        // dp[i] = minimum label that i can refer to.
        for (int i = 1; i < n; ++i) {
            int cur = (t[i] == t[i-1] ? dp[i-1] : prox[dp[i-1]][t[i]-'a']);
            while (i - cur > lim and cur <= i) cur = prox[cur][t[i]-'a'];
            if (cur > i) return false;
            dp[i] = cur;
        }
        return true;
    };
    while (l <= r) {
        int md = l + (r-l+1)/2;
        if (possible(md)) opt = md, r = md-1;
        else l = md+1;
    };
    if (opt == k+1) {
        cout << -1 << endl;
        return;
    }
    possible(opt);
    cout << opt << endl;
    while (opt--) {
        string ns(n, 'a');
        for (int i = 0; i < n; ++i) {
            if (dp[i] == i) ns[i] = s[i];
            else dp[i]++, ns[i] = s[i-1];
        }
        cout << ns << endl;
        swap(s, ns);
    }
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
