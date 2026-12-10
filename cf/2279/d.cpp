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
    array<int, 4> qu;
    for (int i = 0; i < 4; ++i) cin >> qu[i], --qu[i];
    vector<vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v; --u, --v;
        g[u].pb(v), g[v].pb(u);
    }
    vector<array<int, 3>> dist(n, {inf, inf, inf});
    priority_queue<iii, vector<iii>, greater<>> pq;
    dist[qu[1]][0] = 0;
    pq.push({0, qu[1], 0});
    vector<int> adj1(n), adj2(n);
    for (auto v : g[qu[0]]) adj1[v] = 1;
    for (auto v : g[qu[2]]) adj2[v] = 1;
    while (!pq.empty()) {
        auto [d, u, t] = pq.top(); pq.pop();
        if (d != dist[u][t]) continue;
        if (adj1[u] and t == 0) {
            if (u != qu[2]) {
                if (ckmin(dist[u][1], d+1)) pq.push({d+1, u, 1});
            } else {
                if (ckmin(dist[qu[0]][2], d+1)) pq.push({d+1, qu[0], 2});
            }
        }
        if (adj2[u] and t == 1) {
            if (ckmin(dist[u][2], d+3)) pq.push({d+3, u, 2});
        }
        int cost = (t == 1 ? 3 : 1);
        for (auto v : g[u]) {
            if (ckmin(dist[v][t], d+cost)) pq.push({d+cost, v, t});
        }
    }
    //for (int i = 0; i < n; ++i) for (int j = 0; j < 3; ++j) {
    //    //cout << dist[i][j] << " \n"[j==2];
    //}
    if (qu[0] == qu[2]) {
        cout << dist[qu[3]][0] << endl;
    } else {
        cout << dist[qu[3]][2] << endl;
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
// so if the list of visited nodes is:
// x_0 x_1 ... x_{k-1} x_k
//
// we need that x_0 = qu[0], x_1 = qu[1], x_{k-1} = qu[2], x_k = qu[3]
// the cost for x_0->x_1, x_{k-1}->x_k are simply dijkstra distances: the first is dist(qu[1], x_2), the second is dist(x_{k-2}, qu[3]).
// for middle ones: x_i -> x_{i+1}: we arrived on x_i through x_{i-1}. therefore we are on vertex (x_i, x_{i-1}) and we want to go to
// (x_i, x_{i+1}). what is the distance between those two? well, we know that we have a path here. so x_{i-1} --- x_i --- x_{i+1} is itself a path in G!
// then the cost is 2 (assuming optimality of our path, i.e., the edge x_{i-1} x_{i+1} does not exist).
// therefore we pay 3 for moving from (x_i, x_{i-1}) to (x_{i+1}, x_i).
// this triggers us to model the problem as a 3*n-state dijkstra: first state models x_0->x_1, second one the intermediate transitions, and the last one
// the x_{k-1} -> x_k move.
//
// states are (i, j), 0 <= i < n, 0 <= j < 3.
// we start at (qu[1], 0). 
// (u_i, 0) ---> (v_i, 0) with cost 1.
// if you are at a neighbor v of qu[0], you can go from (v, 0) to (v, 1) with cost 1.
// (u_i, 1) ---> (v_i, 1) with cost 3.
// if you are a neighbor v of qu[2], you  can go from (v, 1) to (v, 2) with cost 1.
// (u_i, 2) ---> (v_i, 2) with cost 1.
// answer sits at (qu[3], 2).
