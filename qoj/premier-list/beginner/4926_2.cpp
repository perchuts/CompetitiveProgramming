#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define gato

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
int root;
vector<vector<int>> g;
int solve(int n, vector<ii> edg) {
    g.clear(), g.resize(n);
    for (auto [u, v] : edg) g[u].pb(v), g[v].pb(u);
    int src = 0;
    for (int i = 1; i < n; ++i) if (sz(g[i]) > sz(g[src])) src = i;
    vector<int> alive(n, 1), par(n);
    auto pre = [&] (auto&& self, int u, int p) -> void {
		par[u] = p;
        for (auto v : g[u]) {
            if (v == p) continue;
            self(self, v, u);
        }
    };
    pre(pre, src, src);
    int qt = n;
#ifdef gato
        cout << "src: " << src+1 << endl;
#endif
    while (qt > 1) {
        // we have two places: bounded, unbounded. if answer is outside or in border, we get YES
        // otherwise we get NO
        int inside = 0;
        vector<int> border, is_border(n);
        auto dfs = [&] (auto&& self, int u, int p) -> void {
            if (alive[u]) {
                is_border[u] = 1;
                border.pb(u);
                return;
            }
            for (auto v : g[u]) {
                if (v == p) continue;
                par[v] = u;
                self(self, v, u);
            }
        };
        dfs(dfs, src, src);
        // i would like inside to be >= outside
		cout << inside << " " << qt-inside << endl;
		for (auto x : alive) cout << x;
		cout << sz(border) << endl;
		vector<int> foi;
        while (inside < qt - inside) {
            int u = border.back(); border.pop_back();
			foi.pb(u);
			cout << "rem " << u+1 << " from border" << endl;
            is_border[u] = 0;
            for (auto v : g[u]) {
                if (v != par[u]) {
					cout << "add " << v+1 << " to border" << endl;
					border.pb(v), is_border[v] = 1;
				}
            }
            inside++;
        }
		while (sz(border) < 3) {
			int u = foi.back();
			foi.pop_back();
			border.pb(u);
			is_border[u] = 1;
			inside--;
		}
        vector<int> dentro, fora, mark(n);
        auto dfs2 = [&] (auto&& self, int u, int p) -> void {
            if (is_border[u]) return;
            if (alive[u]) dentro.pb(u), mark[u] = 1;
            for (auto v : g[u]) {
                if (v == p) continue;
                self(self, v, u);
            }
        };
        dfs2(dfs2, src, src);
        for (int i = 0; i < n; ++i) if (!mark[i] and alive[i]) fora.pb(i);
        auto query = [&] (vector<int> qq) {
#ifndef gato
            cout << "? ";
            cout << sz(qq) << " ";
            for (auto x : qq) cout << x+1 << " ";
            cout << endl;
            string s; cin >> s;
            return (s[0] == 'Y');
#else
            vector<int> imp(n);
            cout << "Query: ";
            for (auto u : qq) cout << u+1 << " ";
            cout << endl;
            for (auto u : qq) imp[u] = 1;
            int resp = -1;
            auto go = [&] (auto&& self, int u, int p) -> int {
                int tot = imp[u];
                for (auto v : g[u]) {
                    if (v == p) continue;
                    tot += self(self, v, u);
                };
                if (tot == sz(qq) and resp == -1) resp = u;
                return tot;
            };
            go(go, root, root);
			cout << "resp: " << resp+1 << endl;
            return imp[resp];
#endif
        };
        if (query(border)) {
            for (auto x : dentro) alive[x] = 0, qt--;
        } else {
            for (auto x : fora) alive[x] = 0, qt--;
        }
		exit(0);

    }
    for (int i = 0; i < n; ++i) if (alive[i]) return i;
    return -1;
}

int32_t main() {_
#ifndef gato
    int n; cin >> n;
    vector<ii> edg(n-1);
    for (auto& [u, v] : edg) cin >> u >> v, --u, --v;
    cout << "! ";
    cout << solve(n, edg)+1 << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(4, 15);
        vector<ii> edg;
        vector<int> p(n); iota(all(p), 0), shuffle(all(p), rng);
        root = rnd(0, n-1);
		vector<int> deg(n);
        for (int i = 1; i < n; ++i) {
            int j = rnd(0, i-1);
			deg[p[i]]++, deg[p[j]]++;
            edg.pb({p[i], p[j]});
        }
		bool ok = 0;
		for (int i = 0; i < n; ++i) ok |= (deg[i] >= 3);
		if (!ok) continue;
		cout << n << endl;
		for (auto [x, y] : edg) cout << x+1 << " " << y+1 << endl;
		cout << "root: " << root+1 << endl;
        int my = solve(n, edg);
        if (my != root) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto [x, y] : edg) cout << x+1 << " " << y+1 << endl;
            cout << "Solve: " << my+1 << endl;
            cout << "Hidden: " << root+1 << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
