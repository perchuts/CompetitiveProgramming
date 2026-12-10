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
    vector<vector<ii>> g(n);
    vector<int> wt;
    for (int i = 0; i < m; ++i) {
        int u, v, w; cin >> u >> v >> w;
        g[u].pb({v, w});
		wt.pb(w);
    }
    vector<int> du(n, -1);
    queue<int> q;
    du[0] = 0, q.push(0);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto [v, w] : g[u]) {
            if (du[v] == -1) du[v] = 1 + du[u], q.push(v);
        }
    }
    if (du[n-1] <= k) {
        cout << 0 << endl;
        return;
    }
    auto go = [&] (int cap) {
        vector<int> dist(n, inf);
        dist[0] = 0;
        priority_queue<ii, vector<ii>, greater<>> pq;
		pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (dist[u] != d) continue;
            for (auto [v, w] : g[u]) {
                if (ckmin(dist[v], max(cap, w) + dist[u])) pq.push({dist[v], v});
            }
        }
        return dist[n-1] - k * cap;
    };
    sort(all(wt)), wt.erase(unique(all(wt)), end(wt));
    int ans = inf;
    for (auto w : wt) ckmin(ans, go(w));
    cout << ans << endl;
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
