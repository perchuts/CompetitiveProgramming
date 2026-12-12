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
    int p, q; cin >> p >> q;
    vector<string> grid(n);
    for (auto& x : grid) cin >> x;
    vector<int> dist(n*m, 1e18);
    vector<vector<ii>> g(n*m);
    auto get = [&] (int i, int j) { return m*i+j; };
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == 'L') {
                if (j and grid[i][j-1] != '#') g[get(i, j+1)].pb({get(i, j-1), q});
                if (j+2 < m and grid[i][j+2] != '#') g[get(i, j)].pb({get(i, j+2), q});
                if (i and grid[i-1][j] != '#') g[get(i, j+1)].pb({get(i-1, j), p});
                if (i != n-1 and grid[i+1][j] != '#') g[get(i, j+1)].pb({get(i+1, j), p});
                if (i and grid[i-1][j+1] != '#') g[get(i, j)].pb({get(i-1, j+1), p});
                if (i != n-1 and grid[i+1][j+1] != '#') g[get(i, j)].pb({get(i+1, j+1), p});
            }
            if (grid[i][j] == 'U') {
                if (i and grid[i-1][j] != '#') g[get(i+1, j)].pb({get(i-1, j), q});
                if (i+2 < n and grid[i+2][j] != '#') g[get(i, j)].pb({get(i+2, j), q});
                if (j and grid[i][j-1] != '#') g[get(i+1, j)].pb({get(i, j-1), p});
                if (j != m-1 and grid[i][j+1] != '#') g[get(i+1, j)].pb({get(i, j+1), p});
                if (j and grid[i+1][j-1] != '#') g[get(i, j)].pb({get(i+1, j-1), p});
                if (j != m-1 and grid[i+1][j+1] != '#') g[get(i, j)].pb({get(i+1, j+1), p});
            }
        }
    }
    priority_queue<ii, vector<ii>, greater<>> pq;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == '.') dist[get(i, j)] = 0, pq.push({0, get(i, j)});
        }
    }
    {
        vector<vector<ii>> gr(n*m);
        for (int i = 0; i < n*m; ++i) {
            for (auto [j, w] : g[i]) gr[j].pb({i, w});
        }
        swap(g, gr);
    }
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : g[u]) {
            if (ckmin(dist[v], d + w)) pq.push({dist[v], v});
        }
    }
    int ans = 1e18;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (i != n-1) ckmin(ans, dist[get(i, j)] + dist[get(i+1, j)]);
            if (j != m-1) ckmin(ans, dist[get(i, j)] + dist[get(i, j+1)]);
        }
    }
    cout << (ans == 1e18 ? -1 : ans) << endl;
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
