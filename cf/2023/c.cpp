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

void solve() {
    int n, k; cin >> n >> k;
    vector<vector<int>> a(2, vector<int>(n)), w = a;
    vector<vector<vector<int>>> g(2, vector<vector<int>>(n));
    vector<int> vis(n, -1);
    vector s(2, vector(2, vector(k, 0)));
    for (int j = 0; j < 2; ++j) {
        for (auto& x : a[j]) cin >> x;
        int m; cin >> m;
        for (int i = 0; i < m; ++i) {
            int u, v; cin >> u >> v; --u, --v;
            g[j][u].pb(v);
        }
        auto dfs = [&] (auto&& self, int u) -> void {
            vis[u] = j;
            s[j][a[j][u]][w[j][u]]++;
            for (auto v : g[j][u]) {
                if (vis[v] == j) {
                    assert(w[j][v] == (1 + w[j][u]) % k);
                    continue;
                }
                w[j][v] = (1 + w[j][u]) % k;
                self(self, v);
            }
        };
        dfs(dfs, 0);
    }
    int s1 = accumulate(all(a[0]), 0), s2 = accumulate(all(a[1]), 0);
    if (s1 + s2 == n and abs(s1-s2) == n) {
        cout << "YES" << endl;
        return;
    }
    auto kmp = [&] (vector<int> v) {
        int m = sz(v);
        vector<int> pi(m);
        for (int i = 1, j = 0; i < m; ++i) {
            while (j and v[i] != v[j]) j = pi[j-1];
            if (v[i] == v[j]) j++;
            pi[i] = j;
        }
        return pi;
    };
    vector<vector<int>> shift(2, vector<int>(k));
    for (int j = 0; j < 2; ++j) {
        auto v = s[0][j];
        v.pb(-1);
        for (int i = 0; i < 2*k; ++i) v.pb(s[1][j^1][i%k]);
        auto pi = kmp(v);
        for (int i = 0; i < k; ++i) shift[j][i] = pi[sz(v)-k+i-1];
        //for (auto x : s[0][j]) cout << x << " ";
        //cout << endl;
        //for (auto x : s[1][j^1]) cout << x << " ";
        //cout << endl;
        //for (auto x : v) cout << x << " ";
        //cout << endl;
    }
    for (int i = 0; i < k; ++i) {
        if (shift[0][(k+i-2)%k] + shift[1][i] == 2*k) {
            //cout << i << endl;
            cout << "YES" << endl;
            return;
        }
    }
    cout << "NO" << endl;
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

