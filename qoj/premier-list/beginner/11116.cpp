#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
//#define gato

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ii = pair<int,int>;
using iii = tuple<int,int,int>;

const int inf = 2e9+1;
const int mod = 1e9+7;
const int maxn = 1e5+100;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

vector<vector<ii>> g;
ii sp[maxn][18];
int lvl[maxn], qt;
map<ii, int> mp;


int query(int u, int v) {
    if (u == v) return 0;
    if (mp[{u, v}]) return mp[{u, v}];
    qt++;
#ifndef gato
    cout << "? " << u+1 << " " << v+1 << endl;
    int d; cin >> d;
    mp[{u, v}] = mp[{v, u}] = d;
    return d;
#else
    int uu = u, vv = v;
    //cout << "q: " << u+1 << " " << v+1 << ": ";
    if (lvl[u] < lvl[v]) swap(u, v);
    int d = 0;
    for (int i = 17; ~i; --i) {
        if (lvl[sp[u][i].first] >= lvl[v]) d += sp[u][i].second, u = sp[u][i].first;
    }
    if (u == v) {
        //cout << d << endl;
        mp[{uu, vv}] = mp[{vv, uu}] = d;
        return d;
    }
    for (int i = 17; ~i; --i) {
        if (sp[u][i].first != sp[v][i].first) {
            d += sp[u][i].second, u = sp[u][i].first;
            d += sp[v][i].second, v = sp[v][i].first;
        }
    }
    d += sp[u][0].second + sp[v][0].second;
    mp[{uu, vv}] = mp[{vv, uu}] = d;
    //cout << d << endl;
    return d;
#endif
};

vector<iii> solve(int n) {
    vector<iii> ee;
    auto rec_tree = [&] (auto&& self, vector<int>& v) -> void {
        if (sz(v) == 1) return;
        //cout << "looking at: ";
        //for (auto x : v) cout << x+1 << " ";
        //cout << endl;
        int m = sz(v);
        vector<int> d1(m), d2(m), foi(m);
        int opt = 1;
        for (int i = 1; i < m; ++i) d1[i] = query(v[0], v[i]), opt = (d1[opt] < d1[i] ? i : opt);
        d2[0] = d1[opt];
        for (int i = 1; i < m; ++i) {
            d2[i] = query(v[opt], v[i]);
        }
            //int opt2 = max_element(all(d2)) - begin(d2);
            //for (int i = 0; i < m; ++i) d1[i] = query(v[opt2], v[i]);
        vector<int> diam;
        for (int i = 0; i < m; ++i) {
            if (d1[i] + d2[i] == d1[opt]) diam.pb(i), foi[i] = 1;
        }
        //cout << "diam: ";
        int k = sz(diam);
        sort(all(diam), [&] (int x, int y) { return d1[x] < d1[y]; });
        //for (auto x : diam) cout << v[x]+1 << " ";
        //cout << endl;
        for (int i = 0; i < k-1; ++i) ee.pb({v[diam[i]], v[diam[i+1]], d1[diam[i+1]] - d1[diam[i]]});
        vector<vector<ii>> nv(k);
        map<int, int> z;
        for (int i = 0; i < k; ++i) z[d1[diam[i]]] = i;
        for (int i = 0; i < m; ++i) {
            int a = d1[i], b = d2[i], c = (a+b-d1[opt])/2;
            int d = d1[i]-c;
            //cout << v[i]+1 << " going to " << diam[z[d]]+1 << endl;
            //cout << a << " " << b << " " << c << " " << d << endl;
            nv[z[d]].pb({c, v[i]});
        }
        for (int i = 0; i < k; ++i) {
            for (int j = 0; j < sz(nv[i]); ++j) if (v[diam[i]] == nv[i][j].second) swap(nv[i][j], nv[i][0]);
            for (int j = 1; j < sz(nv[i]); ++j) {
                auto [dx, w] = nv[i][j];
                mp[{v[diam[i]], w}] = mp[{w, v[diam[i]]}] = dx;
                //assert(query(diam[i], w) == dx);
            }
            vector<int> zz;
            for (auto [x, y] : nv[i]) zz.pb(y);
            self(self, zz);
        }
    };
    vector<int> v(n); iota(all(v), 0);
    rec_tree(rec_tree, v);
    return ee;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) {
        int n; cin >> n;
        qt = 0;
        mp.clear();
        auto ans = solve(n);
        cout << "! ";
        for (auto [x, y, z] : ans) cout << x+1 << " " << y+1 << " " << z << ' ';
        cout << endl;
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(100000, 100000);
        vector<int> prufer(n-2), deg(n, 1);
        for (auto& x : prufer) x = rnd(0, n-1), deg[x]++;
        int k = rnd(1, 10);
        vector<iii> edg;
        g.clear(), g.resize(n);
        set<int> ok;
        for (int i = 0; i < n; ++i) if (deg[i] == 1) ok.insert(i);
        for (int i = 0; i < n-2; ++i) {
            int j = *begin(ok);
            ok.erase(j);
            edg.pb({prufer[i], j, rnd(1, k)});
            --deg[prufer[i]], --deg[j];
            if (deg[prufer[i]] == 1) ok.insert(prufer[i]);
        }
        edg.pb({*begin(ok), *next(begin(ok)), rnd(1, k)});
        for (auto [u, v, w] : edg) {
            g[u].pb({v, w});
            g[v].pb({u, w});
        }
        int h = 0;
        auto pre = [&] (auto&& self, int u, int p, int wp = 0) -> void {
            sp[u][0] = {p, wp};
            lvl[u] = 1 + lvl[p];
            h += lvl[u] - 1;
            for (int i = 1; i < 18; ++i) {
                sp[u][i].first = sp[sp[u][i-1].first][i-1].first;
                sp[u][i].second = sp[sp[u][i-1].first][i-1].second + sp[u][i-1].second;
            }
            for (auto [v, w] : g[u]) {
                if (v == p) continue;
                self(self, v, u, w);
            }
        };
        lvl[n] = 0;
        pre(pre, 0, n);
        auto normalize = [&] (vector<iii>& v) {
            for (auto& [x, y, z] : v) if (x < y) swap(x, y);
            sort(all(v));
        };
        //cout << "graph: ";
        //for (auto [x, y, z] : edg) cout << x+1 << " " << y+1 << " " << z << endl;
        //cout << endl;
        auto ee = solve(n);
        normalize(ee), normalize(edg);
        if (ee != edg) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            cout << "graph: ";
            for (auto [x, y, z] : edg) cout << x+1 << " " << y+1 << " " << z << endl;
            cout << endl;
            cout << "solve: ";
            for (auto [x, y, z] : ee) cout << x+1 << " " << y+1 << " " << z << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << " n = " << n << " #query factor = " << fixed << setprecision(5) << (double)qt/n << " k = " << k << endl;
        continue;
        
        auto my = solve(n);
        normalize(my), normalize(edg);
        if (my != edg) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            cout << "graph: ";
            for (auto [x, y, z] : edg) cout << x+1 << " " << y+1 << " " << z << endl;
            cout << endl;
            cout << "solve: ";
            for (auto [x, y, z] : my) cout << x+1 << " " << y+1 << " " << z << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}

