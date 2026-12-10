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
int root, done;
vector<vector<int>> g;
int solve(int n, vector<ii> edg) {
    g.clear(), g.resize(n);
    //  se o cara tem grau 2, vamos comprimi-lo
    //  entao agora todo vertice tem grau 1 ou > 2
    for (auto [u, v] : edg) g[u].pb(v), g[v].pb(u);

    auto query = [&] (vector<int> qq) {
        done++;
#ifndef gato
        cout << "? ";
        cout << sz(qq) << " ";
        for (auto x : qq) cout << x+1 << " ";
        cout << endl;
        string s; cin >> s;
        return (s[0] == 'Y');
#else
        vector<int> imp(n);
        //cout << "Query: ";
        //for (auto u : qq) cout << u+1 << " ";
        //cout << endl;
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
        //cout << "resp: " << resp+1 << endl;
        return imp[resp];
#endif
    };
    vector<int> L;
    for (int i = 0; i < n; ++i) {
        if (sz(g[i]) == 1) L.pb(i);
    }
    if (query(L)) {
        int c_y = 0;
        vector<int> qt(n);
        if (sz(L) == 3) {
            for (int i = 0; i < 3; ++i) for (int j = i+1; j < 3; ++j) {
                vector<int> qq = {L[i], L[j]};
                if (query(qq)) c_y++, qt[L[i]]++, qt[L[j]]++;
            }
        } else {
            for (int j = 0; (1 << j) <= sz(L); ++j) {
                vector<int> qq;
                for (int i = 1; i <= sz(L); ++i) {
                    if (i >> j & 1) qq.pb(L[i-1]);
                }
                if (sz(qq) > 1 and query(qq)) {
                    for (auto x : qq) qt[x]++;
                    c_y++;
                }
            }
        }
        if (c_y) {
            for (int i = 0; i < n; ++i) {
                if (c_y == qt[i]) return i;
            }
        }
        return L.back();
    }
    int ans = 0;
    for (int j = 0; (1 << j) < n; ++j) {
        vector<int> qq;
        for (int i = 0; i < n; ++i) {
            if (sz(g[i]) == 1 or (i >> j & 1)) qq.pb(i);
        }
        ans += (query(qq) << j);
    }
    return ans;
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
        int n = rnd(256, 256);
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
		//cout << n << endl;
		//for (auto [x, y] : edg) cout << x+1 << " " << y+1 << endl;
		//cout << "root: " << root+1 << endl;
        done = 0;
        int my = solve(n, edg);
        if (my != root) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto [x, y] : edg) cout << x+1 << " " << y+1 << endl;
            cout << "Solve: " << my+1 << endl;
            cout << "Hidden: " << root+1 << endl;
            exit(0);
        }
        assert(done <= 9);
        cout << "Accepted on test " << t++ << ": " << done << endl;
    }
#endif
}
