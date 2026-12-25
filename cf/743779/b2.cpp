#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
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
    auto query1 = [&] (vector<int> a) {
        cout << "? " << 1 << " ";
        for (auto x : a) cout << x << " ";
        cout << endl;
        int x; cin >> x;
        return x;
    };
    auto query2 = [&] (int x, int y) {
        cout << "? " << 2 << " " << x+1 << " " << y+1 << endl;
        int z; cin >> z;
        return z;
    };
    int n; cin >> n;
    vector<vector<int>> dd(n-1), adj(n-1);
    for (int i = 1; i < n-1; ++i) dd[query2(0, i)].pb(i);

    adj[0] = dd[0];
    for (auto x : dd[0]) adj[x].pb(0);
    for (int i = 1; i < n-1; ++i) { 
        for (auto v : dd[i]) {
            vector<int> a(n-1, 1);
            for (int j = 0; j < sz(dd[i-1]); ++j) a[dd[i-1][j]] = 1000 * (j+1);
            a[v] = 1e9;
            int k = query1(a);
            adj[v].pb((k-a[v])/1000);
            adj[(k-a[v])/1000].pb(v);
        }
    }
    vector<int> deg(n-1), vis(n-1);
    queue<int> q;
    for (int i = 0; i < n-1; ++i) {
        deg[i] = sz(adj[i]);
        if (deg[i] == 1) q.push(i);
    }
    vector<ii> edg;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        vis[u] = 1;
        for (auto v : adj[u]) {
            if (vis[v]) continue;
            deg[v]--;
            if (vis[v] == 0) edg.pb({u, v});
            if (deg[v] == 1) q.push(v);
        }
    }
     
}

int32_t main() {_
#ifndef gato
    int t = 1; //cin >> t;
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
